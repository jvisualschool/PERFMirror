#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void mirror_begin(uint16_t *frame);
void mirror_stock(uint8_t view, uint8_t genre, uint8_t piece, uint8_t playing,
                  uint8_t step, const int16_t *parameters, const uint32_t *stats);
void mirror_note_at(uint8_t channel, uint8_t pitch, uint8_t velocity, uint8_t step);
void mirror_record(uint8_t id, const uint8_t *data, uint16_t size);
void mirror_draw(uint32_t ms);
uint32_t mirror_hash(void);
void mirror_section(uint8_t section);
void mirror_cc(uint8_t channel, uint8_t cc, uint8_t value);
void mirror_fx_context(uint8_t bank, uint8_t page, uint32_t now);
void mirror_fixture(uint8_t context, uint8_t index, uint32_t ms);
int mirror_page(void);
#ifdef __cplusplus
}
#endif
