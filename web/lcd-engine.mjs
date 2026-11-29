// SPDX-License-Identifier: GPL-3.0-only
export class Performance {
  constructor(buffer) {
    this.data = new Uint8Array(buffer);
    this.view = new DataView(buffer);
    if (String.fromCharCode(...this.data.subarray(0, 4)) !== "PFM1") throw Error("Invalid performance");
    this.rate = this.view.getUint16(4, true);
    this.preroll = this.view.getUint16(6, true);
    this.length = this.view.getUint32(8, true);
    this.records = [];
    let offset = 13;
    for (let i = 0; i < this.data[12]; i++) {
      const id = this.data[offset];
      const size = this.view.getUint16(offset + 1, true);
      offset += 3;
      this.records.push([id, this.data.subarray(offset, offset + size)]);
      offset += size;
    }
    this.frames = new Uint32Array(this.preroll + this.length);
    for (let i = 0; i < this.frames.length; i++) {
      this.frames[i] = offset;
      const flags = this.data[offset + 5];
      offset += 7 + 160 * (flags & 1) + 352 * ((flags >> 1) & 1) + ((flags >> 2) & 1) + 4 * this.data[offset + 6];
    }
    if (offset !== this.data.length || this.rate !== 120) throw Error("Incomplete performance");
  }
}

export class LcdEngine {
  constructor(module, take) {
    this.take = take;
    const wasm = new WebAssembly.Instance(module).exports;
    wasm._initialize();
    this.wasm = wasm;
    const frame = wasm.lcd_begin();
    for (const [id, data] of take.records) {
      new Uint8Array(wasm.memory.buffer, wasm.lcd_record_buffer(), data.length).set(data);
      wasm.lcd_load(id, data.length);
    }
    this.memory = new Uint8Array(wasm.memory.buffer);
    this.base = this.memory.slice();
    this.words = wasm.lcd_words();
    this.parameters = wasm.lcd_parameters();
    this.pixels = new Uint16Array(wasm.memory.buffer, frame, 240 * 240);
    this.tick = -1;
  }

  stepTo(target) {
    const { take, wasm } = this;
    while (this.tick < target) {
      const tick = ++this.tick;
      let p = take.frames[tick];
      const ms = take.view.getUint32(p, true);
      if (!ms) continue;
      const step = take.data[p + 4], flags = take.data[p + 5], count = take.data[p + 6];
      p += 7;
      if (flags & 1) {
        this.memory.set(take.data.subarray(p, p + 160), this.words);
        p += 160;
      }
      if (flags & 2) {
        this.memory.set(take.data.subarray(p, p + 352), this.parameters);
        p += 352;
      }
      if (flags & 4) wasm.lcd_section(take.data[p++]);
      const time = Math.max(0, tick - take.preroll);
      const page = Math.floor(time / (3 * take.rate));
      wasm.lcd_state(page, step, ms);
      for (let i = 0; i < count; i++, p += 4) {
        wasm.lcd_note(take.data[p], take.data[p + 1], take.data[p + 2], take.data[p + 3]);
      }
      // PERF-1 advances its visualizer simulation once per native 33 ms draw.
      if (page !== 39 || time % 4 === 0) wasm.lcd_draw(ms);
    }
  }

  loadCheckpoints(buffer) {
    const data = new Uint8Array(buffer);
    const view = new DataView(buffer);
    if (String.fromCharCode(...data.subarray(0, 4)) !== "LCP1" ||
        view.getUint32(4, true) !== this.memory.length) throw Error("Renderer checkpoint mismatch");
    const blocks = view.getUint32(8, true);
    const pages = [];
    let p = 12 + blocks * 128;
    for (let page = 0; page < 40; page++) {
      const runs = [];
      const n = view.getUint32(p, true);
      p += 4;
      for (let i = 0; i < n; i++, p += 4) {
        const offset = view.getUint16(p, true) * 128, block = view.getUint16(p + 2, true);
        if (offset + 128 > this.memory.length || block >= blocks) throw Error("Invalid checkpoint");
        const index = 12 + block * 128;
        runs.push([offset, data.subarray(index, index + 128)]);
      }
      pages.push(runs);
    }
    if (p !== data.length) throw Error("Truncated checkpoint");
    this.checkpoints = pages;
  }

  seekFrame(frame) {
    const target = this.take.preroll + Math.min(this.take.length - 1, Math.max(0, frame));
    if (target < this.tick || target - this.tick > 3 * this.take.rate) {
      const page = Math.floor((target - this.take.preroll) / (3 * this.take.rate));
      if (target < this.tick || this.checkpoints) {
        this.memory.set(this.base);
        this.tick = -1;
        if (this.checkpoints) {
          for (const [offset, bytes] of this.checkpoints[page]) this.memory.set(bytes, offset);
          this.tick = this.take.preroll + page * 3 * this.take.rate - 1;
        }
      }
    }
    this.stepTo(target);
    return this.pixels;
  }
}
