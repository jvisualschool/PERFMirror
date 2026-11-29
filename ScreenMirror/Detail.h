// Drawn from PERF-1 page, parameter, and MIDI state.
void valueText(char *out, size_t size, int p) {
  if (p == -2) {
    snprintf(out, size, "%s", nameAt(Genres, state[Genre]));
    return;
  }
  if (p < 0 || !haveParameter[p]) {
    snprintf(out, size, "--");
    return;
  }
  const auto &info = Parameters[p];
  const int value = parameter[p];
  const int choice = value - info.low;
  if (info.names && choice >= 0 && choice < info.count) {
    snprintf(out, size, "%s", info.names[choice]);
  } else {
    snprintf(out, size, "%d", p == PATTERN ? value + 1 : value);
  }
}

int currentGroup(int page) {
  if (page == 0 || page >= 38) return 0;
  if (page <= 5) return 1;
  if (page <= 11) return 2;
  if (page <= 16) return 3;
  if (page <= 20) return 4;
  if (page <= 28 || page == 37) return 5;
  if (page <= 30) return 6;
  if (page <= 32) return 7;
  return page == 36 ? 9 : 8;
}

void detailDeck(int page, uint16_t accent) {
  const Page &view = Pages[page];
  label(5, 171, view.name, accent);
  const int group = currentGroup(page);
  for (int i = 0; i < 10; ++i) {
    const bool selected = i == group;
    char tab[] = {tabs[i], 0};
    screen.fillRect(5 + 23 * i, 182, 21, 12, selected ? accent : panelColor);
    label(12 + 23 * i, 184, tab, selected ? background : muted);
  }
  for (int i = 0; i < 4; ++i) {
    const int x = 4 + 59 * i;
    const Knob &knob = view.knobs[i];
    if (!knob.label[0]) continue;
    screen.drawRect(x, 197, 55, 42, line);
    label(x + 3, 200, knob.label, muted, 1, 8);
    char text[20];
    valueText(text, sizeof(text), knob.parameter);
    const int length = strlen(text);
    label(x + 3, length <= 4 ? 211 : 215, text, white, length <= 4 ? 2 : 1, 8);
    if (knob.parameter >= 0 && haveParameter[knob.parameter]) {
      const Parameter &p = Parameters[knob.parameter];
      const int v = parameter[knob.parameter];
      const int slider = p.high > p.low ? constrain((v - p.low) * 45 / (p.high - p.low), 0, 45) : 0;
      screen.drawFastHLine(x + 3, 232, 47, line);
      screen.fillRect(x + 3 + slider, 228, 2, 8, accent);
    }
  }
}

void grid(int left, int top, int w, int h) {
  screen.fillRect(left, top, w, h, 0x1082);
  for (int x = left; x < left + w; x += w / 8) screen.drawFastVLine(x, top, h, panelColor);
  for (int y = top; y < top + h; y += h / 4) screen.drawFastHLine(left, y, w, panelColor);
}

void series(const uint8_t *points, uint16_t color) {
  grid(6, 54, 226, 98);
  if (state[Play]) screen.drawFastVLine(7 + state[Step] * 14, 54, 98, muted);
  for (int i = 0; i < 16; ++i) {
    if (!points[i]) continue;
    const int pitch = points[i] - 1;
    const int y = 141 - pitch % 24 * 3;
    screen.fillRect(8 + 14 * i, y, 8, 3, color);
  }
}

void envelope(int page, uint16_t color) {
  const bool pad = page == 2;
  const bool bass = page == 7;
  const int attack = pad ? parameter[PE_ATK] : bass ? parameter[DE_ATK] : 4;
  const int release = pad ? parameter[PE_REL] : bass ? parameter[DE_DEC] : parameter[Pages[13].knobs[0].parameter];
  const int hold = pad ? parameter[PE_HOLD] : 12;
  const int x0 = 12, x1 = x0 + constrain(attack, 0, 100) * 3 / 4 + 8;
  const int x2 = x1 + constrain(hold, 0, 100) / 2;
  const int x3 = min(225, x2 + constrain(release, 0, 100) + 15);
  grid(6, 53, 226, 99);
  screen.fillTriangle(x0, 144, x1, 65, x1, 144, panelColor);
  screen.fillRect(x1, 65, x2 - x1, 80, panelColor);
  screen.fillTriangle(x2, 65, x2, 144, x3, 144, panelColor);
  screen.drawLine(x0, 144, x1, 65, color);
  screen.drawFastHLine(x1, 65, x2 - x1, color);
  screen.drawLine(x2, 65, x3, 144, color);
  screen.drawFastHLine(x3, 144, 227 - x3, color);
}

void lfo(int page, uint16_t color) {
  const int shape = parameter[page == 3 ? PL_SHAPE : DL_SHAPE];
  const int depth = constrain(parameter[page == 3 ? PL_DEPTH : DL_DEPTH], 0, 100);
  grid(6, 54, 226, 98);
  int last = 104;
  for (int x = 0; x < 212; ++x) {
    const float phase = (x % 106) / 106.0f;
    float wave;
    switch (shape) {
      case 1: wave = 1.0f - fabsf(phase * 4 - 2); break;
      case 2: wave = phase * 2 - 1; break;
      case 3: wave = phase < 0.5f ? 1 : -1; break;
      default: wave = sinf(phase * 6.2832f);
    }
    const int y = 103 - int(wave * (11 + depth * 3 / 10));
    if (x) screen.drawLine(x + 11, last, x + 12, y, color);
    last = y;
  }
}

void filterGraph(int cutoff, int resonance, uint16_t color) {
  grid(6, 54, 226, 98);
  const int x0 = 17 + constrain(cutoff, 0, 100) * 18 / 10;
  const int peak = 99 - constrain(resonance, 0, 100) / 3;
  screen.drawLine(12, 103, x0 - 7, 103, color);
  screen.drawLine(x0 - 7, 103, x0, peak, color);
  screen.drawLine(x0, peak, min(229, x0 + 32), 141, color);
  if (x0 + 32 < 229) screen.drawFastHLine(x0 + 32, 141, 229 - x0 - 32, color);
}

constexpr uint16_t scales[] = {
  0xAB5, 0x6AD, 0x5AB, 0xAD5, 0x6B5, 0x5AD, 0x295, 0x4A9, 0x56B, 0x9AD, 0xAAD, 0x5B3, 0x9CD, 0x9B3
};

void keys(bool global, uint16_t color) {
  const uint8_t whiteKeys[] = {0, 2, 4, 5, 7, 9, 11};
  const uint8_t blackKeys[] = {1, 3, 0, 6, 8, 10};
  const int root = constrain(state[Root], 0, 11);
  const int mode = constrain(state[Mode], 0, 13);
  uint16_t active = 0;
  if (global) {
    for (int note = 0; note < 12; ++note)
      if (scales[mode] & (1 << note)) active |= 1 << ((note + root) % 12);
  } else {
    for (int i = 0; i < 12; ++i)
      if (heldNotes[5][i]) active |= 1u << i;
  }
  for (int i = 0; i < 7; ++i) {
    const int note = whiteKeys[i];
    screen.fillRect(6 + 33 * i, 56, 30, 80, active & (1 << note) ? color : white);
    label(17 + 33 * i, 121, nameAt(Roots, note), background, 1, 2);
  }
  for (int i = 0; i < 6; ++i) {
    if (!blackKeys[i]) continue;
    const int note = blackKeys[i];
    screen.fillRect(28 + 33 * i, 56, 18, 50, active & (1 << note) ? color : panelColor);
    label(31 + 33 * i, 94, nameAt(Roots, note), white, 1, 2);
  }
  char text[24];
  snprintf(text, sizeof(text), "%s %s", nameAt(Roots, root), nameAt(Modes, mode));
  label(7, 149, text, color);
}

void rhythm(uint16_t color) {
  const char *lanes[] = {"KCK", "SNR", "HAT", "PRC"};
  for (int lane = 0; lane < 4; ++lane) {
    const int y = 63 + 23 * lane;
    label(6, y + 3, lanes[lane], muted);
    for (int step = 0; step < 16; ++step) {
      const int x = 35 + 12 * step;
      screen.fillRect(x, y, 10, 13, notes[lane][step] ? color : panelColor);
      if (state[Play] && step == state[Step]) screen.drawRect(x, y, 10, 13, white);
    }
  }
}

void mixer(uint16_t color) {
  const char *names[] = {"PAD", "BASS", "ACID", "PLUCK", "DRUMS"};
  const int params[] = {PAD, BASS, ACID, CM_LVL, PULSE};
  const int lanes[] = {5, 4, 6, 7, 0};
  for (int i = 0; i < 5; ++i) {
    const int x = 8 + 46 * i;
    const int value = constrain(parameter[params[i]], 0, 100);
    screen.fillRect(x, 53, 41, 107, panelColor);
    label(x + 3, 59, names[i], colors[i], 1, 6);
    screen.drawFastVLine(x + 13, 78, 64, muted);
    screen.fillRect(x + 7, 140 - value * 58 / 100, 13, 3, white);
    for (int bar = 0; bar < 8; ++bar)
      screen.fillRect(x + 27, 138 - bar * 7, 7, 5, levels[lanes[i]] > bar * 16 ? colors[i] : line);
    char number[8];
    snprintf(number, sizeof(number), "%d", value);
    label(x + 6, 150, number, color);
  }
}

void setList(uint16_t color) {
  if (!hasSetList) { label(8, 74, "READING SET LIST", muted); return; }
  for (int i = 0; i < 16; ++i) {
    char name[20];
    const unsigned value = setListEntries[i];
    const int x = 8 + (i / 8) * 114, y = 54 + (i % 8) * 13;
    const bool active = value == state[Genre] * 10u + state[Piece] + 1u;
    if (active) screen.fillRect(x - 2, y - 2, 108, 11, panelColor);
    if (value)
      snprintf(name, sizeof(name), "%02d %-8.8s %02u", i + 1, nameAt(Genres, (value - 1) / 10), (value - 1) % 10 + 1);
    else
      snprintf(name, sizeof(name), "%02d --", i + 1);
    label(x, y, name, active ? color : muted, 1, 17);
  }
}

void parameterChart(int page, uint16_t color) {
  const Page &view = Pages[page];
  for (int i = 0; i < 4; ++i) {
    const Knob &knob = view.knobs[i];
    if (!knob.label[0]) continue;
    const int x = 7 + i * 58;
    screen.fillRect(x, 55, 52, 102, panelColor);
    label(x + 2, 61, knob.label, muted, 1, 8);
    if (knob.parameter >= 0 && haveParameter[knob.parameter]) {
      const auto &range = Parameters[knob.parameter];
      const int span = range.high - range.low;
      const int height = span ? constrain((parameter[knob.parameter] - range.low) * 55 / span, 0, 55) : 0;
      screen.drawRect(x + 18, 76, 14, 57, line);
      if (height) screen.fillRect(x + 19, 132 - height, 12, height, color);
    }
    char value[20];
    valueText(value, sizeof(value), knob.parameter);
    label(x + 3, 143, value, color, 1, 8);
  }
}

void detail(int page) {
  const int group = currentGroup(page);
  const uint16_t color = group >= 1 && group <= 5 ? colors[group - 1] : aqua;
  screen.drawFastHLine(4, 28, 232, color);
  label(6, 34, Pages[page].name, color, 2, 18);
  switch (page) {
    case 1: case 4: case 33: case 36: keys(page == 33, color); break;
    case 2: case 7: case 13: envelope(page, color); break;
    case 3: case 8: lfo(page, color); break;
    case 6: filterGraph(parameter[DR_CUT], parameter[DR_RES], color); break;
    case 12: filterGraph(parameter[AC_CUT], parameter[AC_RES], color); break;
    case 9: case 10: case 11: series(notes[4], color); break;
    case 14: case 15: case 16: series(notes[6], color); break;
    case 17: case 18: case 19: case 20: series(notes[7], color); break;
    case 21: case 22: case 24: case 25: case 26: case 27: case 28: case 37: rhythm(color); break;
    case 31: case 32: case 39: mixer(color); break;
    case 34: setList(color); break;
    case 35: label(8, 76, "TRACK CODE", muted, 2); label(8, 111, "--", color, 2); break;
    default: parameterChart(page, color); break;
  }
  detailDeck(page, color);
}
