// SPDX-License-Identifier: GPL-3.0-only
import fs from "node:fs";
import { gzipSync } from "node:zlib";
import { Performance, LcdEngine } from "../web/lcd-engine.mjs";

const asset = name => new URL("../web/assets/" + name, import.meta.url);
const buffer = fs.readFileSync(asset("house-04.perf"));
const take = new Performance(buffer.buffer.slice(buffer.byteOffset, buffer.byteOffset + buffer.length));
const module = await WebAssembly.compile(fs.readFileSync(asset("lcd.wasm")));
const engine = new LcdEngine(module, take);
const uint = value => { const b = Buffer.alloc(4); b.writeUInt32LE(value); return b; };
const parts = [uint(engine.memory.length)];
for (let page = 0; page < 40; page++) {
  engine.stepTo(take.preroll + page * take.rate * 3 - 1);
  const runs = [];
  let offset = -1;
  for (let i = 0; i <= engine.memory.length; i += 128) {
    const a = engine.memory.subarray(i, i + 128);
    const changed = i < engine.memory.length && a.some((v, j) => v !== engine.base[i + j]);
    if (changed && offset < 0) offset = i;
    if (!changed && offset >= 0) {
      runs.push(uint(offset), uint(i - offset), Buffer.from(engine.memory.subarray(offset, i)));
      offset = -1;
    }
  }
  parts.push(uint(runs.length / 3), ...runs);
}
fs.writeFileSync(asset("pages.gz"), gzipSync(Buffer.concat(parts), { level: 9 }));
