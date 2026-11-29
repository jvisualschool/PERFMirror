const ns = "http://www.w3.org/2000/svg";
const element = name => document.createElementNS(ns, name);
const width = 240, rows = 8;
const colors = new Map([[0, "#000000"]]);

function cssColor(rgb) {
  if (!colors.has(rgb)) {
    const r = rgb >> 11, g = (rgb >> 5) & 63, b = rgb & 31;
    const expanded = ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
    colors.set(rgb, "#" + expanded.toString(16).padStart(6, "0"));
  }
  return colors.get(rgb);
}

// Preserve the silhouette of each native LCD color as exact integer SVG geometry.
// Eight-row bands isolate frequently changing meters from labels and other controls.
export class VectorLcd {
  constructor(group, pixels) {
    this.pixels = pixels;
    this.words = new Uint32Array(pixels.buffer, pixels.byteOffset, pixels.length / 2);
    this.last = new Uint32Array(this.words.length);
    this.bands = [];
    for (let y = 0; y < width; y += rows) {
      const layer = element("g");
      group.appendChild(layer);
      this.bands.push({ layer, paths: new Map(), ready: false });
    }
  }

  draw() {
    const bandWords = width * rows / 2;
    for (let band = 0; band < this.bands.length; band++) {
      const record = this.bands[band];
      const start = band * bandWords, end = start + bandWords;
      let n = start;
      while (n < end && this.words[n] === this.last[n]) n++;
      if (record.ready && n === end) continue;
      this.last.set(this.words.subarray(start, end), start);
      this.drawBand(record, band * rows);
      record.ready = true;
    }
  }

  drawBand({ layer, paths }, y0) {
    const commands = new Map();
    for (let y = y0; y < y0 + rows;) {
      const offset = y * width;
      let height = 1;
      while (y + height < y0 + rows) {
        const other = offset + height * width;
        let x = 0;
        while (x < width && this.pixels[offset + x] === this.pixels[other + x]) x++;
        if (x !== width) break;
        height++;
      }
      for (let x = 0; x < width;) {
        const color = this.pixels[offset + x];
        let right = x + 1;
        while (right < width && this.pixels[offset + right] === color) right++;
        if (color) {
          let ops = commands.get(color);
          if (!ops) commands.set(color, ops = []);
          const run = right - x;
          ops.push("M" + x + " " + y + "h" + run + "v" + height + "h-" + run + "z");
        }
        x = right;
      }
      y += height;
    }
    for (const [color, path] of paths) {
      if (!commands.has(color)) { path.remove(); paths.delete(color); }
    }
    for (const [color, ops] of commands) {
      let path = paths.get(color);
      if (!path) {
        path = element("path");
        path.setAttribute("fill", cssColor(color));
        layer.appendChild(path);
        paths.set(color, path);
      }
      const d = ops.join("");
      if (d !== path.geometry) {
        path.setAttribute("d", d);
        path.geometry = d;
      }
    }
  }
}
