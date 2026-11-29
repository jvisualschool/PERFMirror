#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <cstdlib>
#include <cstring>
#include "Names.h"

namespace {
constexpr int width = 240;
constexpr uint16_t background = 0x0861, panelColor = 0x18C3, line = 0x39E7;
constexpr uint16_t white = 0xFFFF, muted = 0xA514, yellow = 0xFE00, aqua = 0x565F;
constexpr uint16_t colors[] = {0x849F, 0xFA49, 0xAFE2, 0x075F, 0xFD40};
constexpr int laneMap[] = {0, 2, 1, 3, 4, 6, 5, 7};  // Performance display order.
constexpr char tabs[] = "TPBALRSMGJ";
constexpr int fieldCount = 15;

Arduino_SWSPI displayBus(-1, 39, 48, 47, -1);
Arduino_ESP32RGBPanel panel(
  18, 17, 16, 21, 11, 12, 13, 14, 0, 8, 20, 3, 46, 9, 10, 4, 5, 6, 7, 15,
  1, 10, 8, 50, 1, 10, 8, 20, 0, 12000000, false, 0, 0, 480 * 10);
Arduino_RGB_Display display(480, 480, &panel, 0, false, &displayBus, -1,
  st7701_type9_init_operations, sizeof(st7701_type9_init_operations));
Arduino_Canvas screen(width, width, nullptr);

enum Field { View, Genre, Piece, Play, Step, Tempo, Root, Mode, Evolve, Motion,
             Drift, PadSound, BassSound, AcidSound, PluckSound };
int state[fieldCount];
int drumKit = 0;
uint8_t levels[8], notes[8][16];
uint32_t lastState = 0, lastDraw = 0;
bool connected = false, ready = false;
char message[180];
size_t used = 0;

template <size_t n>
const char *nameAt(const char *const (&names)[n], int i) {
  return i >= 0 && i < int(n) ? names[i] : "--";
}

void label(int x, int y, const char *s, uint16_t c = white, int size = 1, int limit = 30) {
  screen.setCursor(x, y);
  screen.setTextColor(c);
  screen.setTextSize(size);
  for (int i = 0; s[i] && i < limit; ++i) screen.write(toupper((unsigned char)s[i]));
}

void present() {
  const uint16_t *pixels = screen.getFramebuffer();
  uint16_t *dest = display.getFramebuffer();
  for (int y = 0; y < width; ++y) {
    uint16_t *top = dest + y * width * 4;
    for (int x = 0; x < width; ++x) {
      top[x * 2] = top[x * 2 + 1] = pixels[y * width + x];
    }
    memcpy(top + width * 2, top, width * 2 * sizeof(uint16_t));
  }
  display.flush();
}

void headline() {
  char title[32];
  snprintf(title, sizeof(title), "%02d %s", state[Piece] + 1, nameAt(Genres, state[Genre]));
  label(6, 9, title, yellow);
  const char *root = nameAt(Roots, state[Root]);
  const char *mode = nameAt(Modes, state[Mode]);
  snprintf(title, sizeof(title), "%s %s", root, mode);
  label(81, 9, title, white, 1, 17);
  snprintf(title, sizeof(title), "%d", state[Tempo]);
  label(189, 9, title, white);
  label(214, 9, "BPM", aqua);
  screen.drawFastHLine(0, 22, width, line);
}

void ticker() {
  for (int i = 0; i < 16; ++i) {
    screen.fillRect(6 + 14 * i, 49, 11, 7,
       state[Play] && i == state[Step] ? yellow : i % 4 == 0 ? muted : line);
  }
}

void deck(bool perform) {
  label(6, 171, perform ? "PERFORM" : "TEMPO", perform ? colors[2] : aqua);
  for (int i = 0; i < 10; ++i) {
    char tab[] = {tabs[i], 0};
    screen.fillRect(5 + 23 * i, 182, 21, 12, panelColor);
    label(12 + 23 * i, 184, tab, !perform && i == 0 ? white : muted);
  }
  const int knobFields[] = {Tempo, Evolve, Motion, Drift};
  const char *normal[] = {"TEMPO", "EVOLVE", "MOTION", "DRIFT"};
  const char *effects[] = {"FILTER", "CRUSH", "THROW", "WASH"};
  for (int i = 0; i < 4; ++i) {
    const int x = 4 + 59 * i;
    screen.drawRect(x, 197, 55, 42, line);
    label(x + 3, 200, perform ? effects[i] : normal[i], muted);
    char value[8] = "--";
    if (!perform) snprintf(value, sizeof(value), "%d", state[knobFields[i]]);
    label(x + 3, 212, value, white, 2);
    if (!perform) {
      const int v = state[knobFields[i]] - (i ? 0 : 70);
      screen.drawFastHLine(x + 3, 235, 48, panelColor);
      screen.drawFastHLine(x + 3, 235, constrain(v * 48 / (i ? 100 : 120), 0, 48), aqua);
    }
  }
}

void home() {
  const char *names[] = {"PAD", "BASS", "ACID", "PLUCK", "DRUMS"};
  const char *sounds[] = {nameAt(PadSounds, state[PadSound]), nameAt(BassSounds, state[BassSound]),
    nameAt(AcidSounds, state[AcidSound]), nameAt(PluckSounds, state[PluckSound]), nameAt(Kits, drumKit)};
  const int voices[] = {5, 4, 6, 7};
  label(6, 31, state[Play] ? "GROOVE" : "STOPPED");
  ticker();
  for (int i = 0; i < 5; ++i) {
    const int x = 4 + 47 * i;
    screen.fillRect(x, 60, 44, 106, panelColor);
    screen.drawFastHLine(x, 60, 44, colors[i]);
    label(x + 2, 65, names[i], colors[i]);
    for (int j = 0; j < 16; ++j) {
      const int s = (state[Step] + 1 + j) & 15;
      const int n = i == 4 ? notes[0][s] | notes[1][s] | notes[2][s] | notes[3][s] : notes[voices[i]][s];
      if (n > 0) screen.fillRect(x + 2 + j * 2, i == 4 ? 128 - (n % 6) * 8 : 144 - (n % 24) * 2, 2, 3, colors[i]);
    }
    const int v = i == 4 ? max(max(levels[0], levels[1]), max(levels[2], levels[3])) : levels[voices[i]];
    for (int j = 0; j < 11; ++j) screen.fillRect(x + 39, 143 - j * 6, 3, 4, v > j * 11 ? colors[i] : line);
    screen.drawFastHLine(x + 2, 150, 40, line);
    label(x + 2, 154, sounds[i], muted, 1, 6);
  }
}

void performance() {
  const char *names[] = {"KCK", "HAT", "SNR", "PRC", "BAS", "ACD", "PAD", "PLK"};
  const uint16_t shades[] = {colors[4], aqua, yellow, colors[0], colors[1], colors[2], colors[0], colors[3]};
  label(6, 31, state[Play] ? "GROOVE" : "STOPPED", white, 2);
  ticker();
  for (int i = 0; i < 8; ++i) {
    const int x = 4 + 29 * i;
    screen.fillRect(x, 68, 26, 62, panelColor);
    screen.drawFastHLine(x, 68, 26, shades[i]);
    label(x + 4, 73, names[i], shades[i]);
    for (int j = 0; j < 8; ++j) {
      screen.fillRect(x + 6, 119 - j * 4, 15, 3,
        levels[laneMap[i]] > j * 16 ? shades[i] : line);
    }
  }
  for (int i = 0; i < 4; ++i) {
    char text[] = "SCENE 1";
    text[6] = '1' + i;
    screen.fillRect(4 + 59 * i, 135, 55, 13, panelColor);
    label(8 + 59 * i, 138, text, muted);
  }
  label(5, 154, "FX --", muted);
  label(137, 154, "MOOD --", muted);
}

void render() {
  screen.fillScreen(background);
  if (!connected) {
    label(42, 100, "PERF-1 MIRROR", white, 2);
    label(51, 133, "WAITING FOR FM-1", aqua);
  } else {
    const bool perform = state[View] == 38;
    headline();
    if (perform) performance(); else home();
    deck(perform);
  }
  present();
}

bool values(const char *p, int *out, int count) {
  for (int i = 0; i < count; ++i) {
    char *end;
    long v = strtol(p, &end, 10);
    if (end == p || v < -1 || v > 255) return false;
    out[i] = int(v);
    p = end;
  }
  return *p == '\0';
}

void receive() {
  if (message[0] == 'S' && message[1] == ' ') {
    int next[fieldCount + 1];
    if (!values(message + 2, next, fieldCount + 1) || (next[View] != 0 && next[View] != 38)) return;
    const bool report = !connected || state[View] != next[View];
    memcpy(state, next, sizeof(state));
    drumKit = next[fieldCount];
    connected = true;
    lastState = millis();
    if (report) Serial.printf("VIEW %s\n", state[View] == 38 ? "PERFORM" : "TEMPO");
  } else if (message[0] == 'N' && message[1] == ' ') {
    int event[4];
    if (!values(message + 2, event, 4) || event[0] < 0 || event[0] >= 8 ||
        event[1] < 0 || event[1] > 127 || event[2] < 0 || event[2] > 127 ||
        event[3] < 0 || event[3] >= 16) return;
    levels[event[0]] = event[2];
    notes[event[0]][event[3]] = event[1] + 1;
  } else if (!strcmp(message, "?")) {
    Serial.printf("STATUS %s %s %d %d %d %d\n", connected ? "LIVE" : "WAITING",
      state[View] == 38 ? "PERFORM" : "TEMPO", state[Genre], state[Piece], state[Tempo], state[Play]);
  }
}
}  // namespace

void setup() {
  Serial.setRxBufferSize(2048);
  Serial.begin(115200);
  pinMode(38, OUTPUT);
  digitalWrite(38, LOW);
  if (!display.begin() || !screen.begin()) {
    Serial.println("DISPLAY_ERROR");
    return;
  }
  if (ledcSetClockSource(LEDC_USE_RC_FAST_CLK) && ledcAttach(38, 150, 8)) ledcWrite(38, 180);
  else digitalWrite(38, HIGH);
  ready = true;
  render();
  Serial.println("DISPLAY_OK 480x480");
}

void loop() {
  if (!ready) { delay(20); return; }
  while (Serial.available()) {
    const char c = Serial.read();
    if (c == '\n') {
      if (used < sizeof(message)) {
        message[used] = 0;
        receive();
      }
      used = 0;
    } else if (c != '\r' && used < sizeof(message)) {
      message[used++] = c;
    }
  }
  const uint32_t now = millis();
  if (now - lastDraw >= 66) {
    if (connected && now - lastState >= 1800) {
      connected = false;
      memset(notes, 0, sizeof(notes));
      memset(levels, 0, sizeof(levels));
    }
    if (connected || now - lastDraw >= 250) {
      for (uint8_t &level : levels) level = level * 4 / 5;
      render();
      lastDraw = now;
    }
  }
  delay(2);
}
