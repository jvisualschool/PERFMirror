// SPDX-License-Identifier: GPL-3.0-only
#include "PerfDisplay.h"

static uint16_t pixels[240 * 240];
static uint32_t words[40];
static int16_t parameters[176];
static uint8_t record[3840];

#define EXPORT(name) __attribute__((export_name(#name)))
EXPORT(lcd_begin) uint16_t *lcd_begin(void) {
    mirror_begin(pixels);
    return pixels;
}
EXPORT(lcd_record_buffer) uint8_t *lcd_record_buffer(void) { return record; }
EXPORT(lcd_words) uint32_t *lcd_words(void) { return words; }
EXPORT(lcd_parameters) int16_t *lcd_parameters(void) { return parameters; }
EXPORT(lcd_load) void lcd_load(int id, int length) { mirror_record(id, record, length); }
EXPORT(lcd_state) void lcd_state(int page, int step, unsigned ms) {
    words[1] = ms;
    mirror_stock(page, words[20], words[21], words[11] & 1, step, parameters, words);
}
EXPORT(lcd_section) void lcd_section(int section) { mirror_section(section); }
EXPORT(lcd_note) void lcd_note(int ch, int key, int velocity, int step) {
    mirror_note_at(ch, key, velocity, step);
}
EXPORT(lcd_draw) void lcd_draw(unsigned ms) { mirror_draw(ms); }
