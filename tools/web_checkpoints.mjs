// SPDX-License-Identifier: GPL-3.0-only
import fs from "node:fs";
import { Performance, LcdEngine } from "../web/lcd-engine.mjs";

const asset = name => new URL("../web/assets/" + name, import.meta.url);
const buffer = fs.readFileSync(asset("house-04.perf"));
const take = new Performance(buffer.buffer.slice(buffer.byteOffset, buffer.byteOffset + buffer.length));
const module = await WebAssembly.compile(fs.readFileSync(asset("lcd.wasm")));
const engine = new LcdEngine(module, take);
const uint = value => { const b = Buffer.alloc(4); b.writeUInt32LE(value); return b; };
const chunks = [], keys = new Map(), pages = [];
const blockSize = 128;
for (let page = 0; page < 40; page++) {
  engine.stepTo(take.preroll + page * take.rate * 3 - 1);
  const entries = [];
  for (let off = 0; off < engine.memory.length; off += blockSize) {
    const bytes = engine.memory.subarray(off, off + blockSize);
    if (!bytes.some((v, j) => v !== engine.base[off + j])) continue;
    const copy = Buffer.from(bytes);
    const key = copy.toString("base64");
    if (!keys.has(key)) { keys.set(key, chunks.length); chunks.push(copy); }
    const entry = Buffer.alloc(4);
    entry.writeUInt16LE(off / blockSize);
    entry.writeUInt16LE(keys.get(key), 2);
    entries.push(entry);
  }
  pages.push(uint(entries.length), ...entries);
}
fs.writeFileSync(asset("pages.perf"), Buffer.concat([
  Buffer.from("LCP1"), uint(engine.memory.length), uint(chunks.length), ...chunks, ...pages
]));
