#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <esp_heap_caps.h>
#include "PerfDisplay.h"

SET_LOOP_TASK_STACK_SIZE(24576);

namespace {
constexpr int width = 240;
constexpr size_t maxPacket = 3840 + 4;
Arduino_SWSPI displayBus(-1, 39, 48, 47, -1);
Arduino_ESP32RGBPanel panel(
  18, 17, 16, 21, 11, 12, 13, 14, 0, 8, 20, 3, 46, 9, 10, 4, 5, 6, 7, 15,
  1, 10, 8, 50, 1, 10, 8, 20, 0, 12000000, false, 0, 0, 480 * 10);
Arduino_RGB_Display display(480, 480, &panel, 0, false, &displayBus, -1,
  st7701_type9_init_operations, sizeof(st7701_type9_init_operations));
uint16_t *frame;
uint8_t packet[maxPacket];
size_t length;
int halfByte = -1;
bool receiving, live;
uint32_t lastState, lastDraw, deviceTime;

void present() {
  uint16_t *target = display.getFramebuffer();
  for (int y = 0; y < width; ++y) {
    uint16_t *top = target + y * width * 4;
    for (int x = 0; x < width; ++x) top[2*x] = top[2*x+1] = frame[y*width+x];
    memcpy(top + width*2, top, width*2*sizeof(uint16_t));
  }
  display.flush();
}

void waiting() {
  display.fillScreen(0);
  display.setTextColor(0xFFFF);
  display.setTextSize(2);
  display.setCursor(124, 230);
  display.print("WAITING FOR PERF-1");
  display.flush();
}

// Explicit USB screenshot request. Read the displayed 480px panel buffer.
void sendScreenshot() {
  constexpr unsigned side = 480;
  const uint16_t *source = display.getFramebuffer();
  uint16_t row[2 + 2*side];
  Serial.println("IMAGE 480 480 RGB565LE");
  for (unsigned y = 0; y < side; ) {
    const uint16_t *line = source + y*side;
    unsigned repeats = 1;
    while (y+repeats < side && memcmp(line, line+repeats*side, side*2) == 0) ++repeats;
    unsigned words = 2;
    for (unsigned x = 0; x < side; ) {
      unsigned end = x+1;
      while (end < side && line[end] == line[x]) ++end;
      row[words++] = end-x;
      row[words++] = line[x];
      x = end;
    }
    row[0] = repeats;
    row[1] = (words-2)/2;
    Serial.write((const uint8_t *)row, words*sizeof(uint16_t));
    y += repeats;
  }
}

void dispatch() {
  if (length < 3 || halfByte != -1) return;
  size_t n = length - 2;
  uint16_t crc = 0xffff;
  for (size_t i = 0; i < n; ++i) {
    crc ^= uint16_t(packet[i]) << 8;
    for (int bit = 0; bit < 8; ++bit) crc = crc & 0x8000 ? (crc << 1) ^ 0x1021 : crc << 1;
  }
  if (packet[n] != (crc & 255) || packet[n+1] != (crc >> 8)) return;
  switch (packet[0]) {
    case 'I':
      if (n == 1 && !live) sendScreenshot();
      break;
    case 'R':
      if (n == 1) { live = false; mirror_begin(frame); waiting(); Serial.println("READY PERF1 2"); }
      break;
    case 'O':
      if (n >= 2) mirror_record(packet[1], packet+2, n-2);
      break;
    case 'S': case 'T': {
      uint32_t stats[40];
      int16_t parameters[176];
      if (n != 6 + sizeof(stats) + sizeof(parameters) + (packet[0] == 'T' ? 2 : 0) || packet[1] >= 40 ||
          packet[2] >= 22 || packet[3] >= 10 || packet[4] > 1 || packet[5] >= 16) break;
      memcpy(stats, packet+6, sizeof stats);
      memcpy(parameters, packet+6+sizeof stats, sizeof parameters);
      bool changed = !live || mirror_page() != packet[1];
      deviceTime = stats[1];
      lastState = millis();
      mirror_stock(packet[1], packet[2], packet[3], packet[4], packet[5], parameters, stats);
      live = packet[0] == 'S';
      if (!live) {
        mirror_fixture(packet[n-2], packet[n-1], deviceTime);
        mirror_draw(deviceTime);
        present();
        Serial.printf("FRAME %u %08lx\n", packet[1], (unsigned long)mirror_hash());
      } else if (changed) Serial.printf("VIEW %02u\n", packet[1]);
      break;
    }
    case 'D':
      if (n == 2) mirror_section(packet[1]);
      break;
    case 'C':
      if (n == 4 && packet[1] < 16 && packet[2] < 128 && packet[3] < 128)
        mirror_cc(packet[1], packet[2], packet[3]);
      break;
    case 'N':
      if (live && n >= 5 && (n-1) % 4 == 0) {
        for (size_t i = 1; i < n; i += 4)
          if (packet[i]<16 && packet[i+1]<128 && packet[i+2]<128 && packet[i+3]<16)
            mirror_note_at(packet[i], packet[i+1], packet[i+2], packet[i+3]);
      }
      break;
  }
}
void receive(uint8_t c) {
  if (c == '@') { receiving = true; length = 0; halfByte = -1; return; }
  if (!receiving) return;
  if (c == '\n') { receiving = false; dispatch(); return; }
  int v = c >= '0' && c <= '9' ? c-'0' : c >= 'a' && c <= 'f' ? c-'a'+10 : -1;
  if (v < 0 || length >= sizeof packet) { receiving = false; return; }
  if (halfByte < 0) halfByte = v;
  else { packet[length++] = (halfByte << 4) | v; halfByte = -1; }
}
}

void setup() {
  Serial.setRxBufferSize(16384);
  Serial.begin(460800);
  pinMode(38, OUTPUT);
  digitalWrite(38, LOW);
  frame = (uint16_t *)heap_caps_calloc(width*width, sizeof(uint16_t), MALLOC_CAP_SPIRAM);
  if (!frame || !display.begin()) { frame = nullptr; Serial.println("DISPLAY_ERROR"); return; }
  if (ledcSetClockSource(LEDC_USE_RC_FAST_CLK) && ledcAttach(38, 150, 8)) ledcWrite(38, 180);
  else digitalWrite(38, HIGH);
  mirror_begin(frame);
  waiting();
  Serial.println("READY PERF1 2");
}
void loop() {
  if (!frame) { delay(50); return; }
  while (Serial.available()) receive(Serial.read());
  uint32_t now = millis();
  if (live && now-lastState > 1800) { live = false; waiting(); }
  if (live && now-lastDraw >= 33) {
    mirror_draw(deviceTime + (now-lastState));
    present();
    lastDraw = now;
  }
  delay(1);
}
