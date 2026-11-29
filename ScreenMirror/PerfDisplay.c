// SPDX-License-Identifier: GPL-3.0-only
// LCD and read-only platform port for the unmodified PERF-1 v1.1.0 renderer.
#define EN_HOST 1
#define EN_VERSION "1.1.0"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "PerfDisplay.h"

static uint16_t *pixels;
static uint32_t clock_ms, metrics[40];
static void lcd_sync(void) {}
static void lcd_fill(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint16_t color)
{
    for (uint32_t j = y; j < y + h && j < 240; ++j)
        for (uint32_t i = x; i < x + w && i < 240; ++i)
            pixels[j * 240 + i] = color;
}
static void lcd_blit(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const uint16_t *source)
{
    for (uint32_t j = 0; j < h && y + j < 240; ++j)
        for (uint32_t i = 0; i < w && x + i < 240; ++i) {
            uint16_t c = source[j * w + i];
            pixels[(y + j) * 240 + x + i] = (c >> 8) | (c << 8);
        }
}
// The original places the scratch canvas in an FM-1 linker section.
#pragma push_macro("__attribute__")
#define __attribute__(x)
#include "gfx.c"
#pragma pop_macro("__attribute__")
#include "app/app.h"
#include "app/project.c"
#include "app/ui.c"

static struct { uint8_t *bytes; uint16_t size; } records[OBJ_NOBJ];
static int loaded = -1, reload_bank = 1;
static uint8_t pad_held[128];
static int64_t last_draw = -1;
static int last_step = -1;
static uint32_t overlay_until, remote_until, last_activity;
static uint8_t saved_viz, boot_card;
void mirror_voice_names(const uint8_t *packed, int count);

uint32_t plat_ms(void) { return clock_ms; }
uint32_t plat_cpu_pct(void) { return metrics[2]; }
uint32_t plat_cpu1_pct(void) { return metrics[3]; }
uint32_t plat_core2(void) { return metrics[4]; }
uint32_t plat_xruns(void) { return metrics[5]; }
uint32_t plat_late(void) { return metrics[6]; }
uint32_t plat_peak_pct(void) { return metrics[17] ? metrics[7] * 100u / metrics[17] : 0; }
uint32_t plat_battery(void) { return metrics[34]; }
int plat_usb_power(void) { return 1; }
int plat_usb_host_state(void) { return 0; }
void plat_usb_host_diag(char *b) { b[0] = 0; }
void plat_wire_diag(char *b) { b[0] = 0; }
int plat_store_load(uint32_t id, void *dst, uint32_t limit)
{
    if (id >= OBJ_NOBJ || !records[id].bytes || records[id].size > limit) return -1;
    memcpy(dst, records[id].bytes, records[id].size);
    return records[id].size;
}

static void invalidate(void)
{
    memset(ui.sig, 0, sizeof ui.sig);
    cv_rows_reset();
}
void mirror_begin(uint16_t *frame)
{
    pixels = frame;
    loaded = last_step = -1;
    last_draw = -1;
    overlay_until = remote_until = last_activity = clock_ms = 0;
    saved_viz = boot_card = fx_bank = en_sec = en_bars = en_deg = en_cm_note = en_cm_count = 0;
    trip_z = trip_tw = 0;
    trip_dir = 1.0f;
    trip_sn = 0;
    en_pad_level = en_bass_level = en_acid_level = en_cm_level = 0;
    en_acid_glow = 0;
    memset((void *)en_drum_glow, 0, sizeof en_drum_glow);
    memset(&rm, 0, sizeof rm);
    memset(&hm, 0, sizeof hm);
    memset(pixels, 0, 240*240*sizeof *pixels);
    mirror_voice_names(NULL, 0);
    reload_bank = 1;
    memset(&ui, 0, sizeof ui);
    memset(&glob, 0, sizeof glob);
    memset(&vz, 0, sizeof vz);
    memset(pad_held, 0, sizeof pad_held);
    for (int i = 0; i < OBJ_NOBJ; ++i) {
        free(records[i].bytes);
        records[i].bytes = NULL;
        records[i].size = 0;
    }
    for (int i = 0; i < EN_NFXS; ++i) ui.fxs[i] = EN_FXS_DEF[i];
    ui.touched = ui.pat_key = ui.smp_cur = -1;
    ui.gr_all = ui.mood = 50;
    ui.jam_oct = 2;
    ui.scene_quant = ui.dj_len = ui.dj_break = ui.dj_fillon = ui.smp_gap = 1;
    ui.gx_pat = GX_PRE[0].pat;
    en_bs_pos = en_prog_pos = en_walk_next = -1;
    invalidate();
}
void mirror_record(uint8_t id, const uint8_t *data, uint16_t size)
{
    if (id >= OBJ_NOBJ || size > PLAT_STORE_MAX) return;
    if (size && !ui_restore_valid(id, data, size)) return;
    int had_record = records[id].size != 0;
    if (size == records[id].size && (!size || !memcmp(data, records[id].bytes, size))) return;
    uint8_t *replacement = size ? malloc(size) : NULL;
    if (size && !replacement) return;
    if (size) memcpy(replacement, data, size);
    free(records[id].bytes);
    records[id].bytes = replacement;
    records[id].size = size;
    if (id == OBJ_GLOB) {
        memset(&glob, 0, sizeof glob);
        glob_load();
        ui.scan = (ui.scan & 1) | (glob.sl_rsv[2] >> 3 & 1) << 1;
        ui.sl_pos = (uint8_t)sl_find();
    } else if (id == OBJ_VOICES) {
        mirror_voice_names(size ? data+8 : NULL, size ? rd32(data+4) : 0);
    } else if (id == OBJ_SET && size >= 8) {
        // All historical SET1 versions start with the same counted settings array.
        unsigned n = rd16(data + 4), q = 8 + n;
        int candidate = -1;
        // A saved change belonging to one effect is evidence for its edit sheet.
        for (int page = 0; had_record && loaded >= 0 && page < NFXP; ++page) {
            if (FXP[page].bit == 63) continue;
            for (int k = 0; k < 4; ++k) {
                int kind = FXP[page].c[k].kind, i = FXP[page].c[k].idx;
                if (kind == KN_NONE || kind == KN_PRESET || kind == KN_PAR || kind == KN_TGT || kind == KN_PTGT) continue;
                if ((unsigned)i < n && data[8+i] != ui.fxs[i]) {
                    if (candidate == -1) candidate = page;
                    else if (candidate != page) candidate = -2;
                }
            }
        }
        if (candidate >= 0) mirror_fx_context(0, candidate+1, clock_ms);
        for (int i = 0; i < EN_NFXS; ++i) ui.fxs[i] = i < n ? data[8 + i] : EN_FXS_DEF[i];
        for (int i = 0; i < 11; ++i) *uiv(i) = data[q+i];
        unsigned viz = data[q+15], special = (data[q+11] >> 5) & 3;
        ui.viz = (viz & 7) < 7 ? viz & 7 : special == 1 ? VZ_THEORY : special == 2 ? VZ_TRIP : VZ_AUTO;
        saved_viz = ui.viz;
        if (ui.saver_on) ui.viz = VZ_AUTO;
        ui.centre_imp = viz >> 7;
        unsigned tail = (q + 16 + 1) & ~1u;
        unsigned usb = rd16(data + tail + 2);
        ui.scan = (usb >> 2 & 1) | (glob.sl_rsv[2] >> 3 & 1) << 1;
        ui.midi_map = usb >> 12 & 7;
        ui.usb_fixed = usb & 1;
        ui.save_stop = usb >> 1 & 1;
        ui.dj_rounds = usb >> 3 & 7;
        ui.dj_ramp = usb >> 6 & 7;
        ui.intro = usb >> 9 & 7;
        ui.min_ch = (data[q+11] & 31) <= 16 ? data[q+11] & 31 : 0;
        ui.cc_mode = viz >> 4 & 3;
        ui.gx_tgt = data[q+13] < NTGT ? data[q+13] : 0;
        ui.pm_tgt = data[q+14] < NTGT ? data[q+14] : 0;
        for (int page = 0; page < NFXP; ++page)
            for (int k = 0; k < 4; ++k) {
                const int id = K_FXP + 4*page+k, kind = FXP_CTL(id).kind;
                if (kind == KN_NONE || kind == KN_PAR || kind == KN_PRESET || kind == KN_TGT || kind == KN_PTGT) continue;
                unsigned idx = FXP_CTL(id).idx;
                uint8_t *v = FXP_UI(id) ? (idx < 11 ? uiv(idx) : NULL) : (idx < EN_NFXS ? &ui.fxs[idx] : NULL);
                if (v) {
                    int lo, hi;
                    fxp_range(id, &lo, &hi);
                    if (*v < lo) *v = lo;
                    if (*v > hi) *v = hi;
                }
            }
        ui.gx_pat = rd16(data + tail);
        ui.gx_preset = data[q+12] < NGXP ? data[q+12] : 0;
    } else reload_bank = 1;
    invalidate();
}

void mirror_engine_parameters(const int16_t *, uint16_t, uint8_t);
int mirror_midi_part(int map, int channel, int note);
static void load_piece(int genre, int piece)
{
    proj.genre = genre;
    proj.piece = piece;
    image_load(genre);
    take(piece);
    ui.sl_pos = (uint8_t)sl_find();
    uint8_t fx[PX_NFX];
    project_fx_get(fx);
    for (int i = 0; i < PX_NFX; ++i) ui.fxs[PX_FXS[i]] = fx[i];
    for (int i = 0; i < 16; ++i) {
        en_bs[i] = proj.bs[i];
        en_bs_hist[i] = 0;
        unsigned bit = i * 9, off = bit / 8;
        unsigned ac = ((proj.acl[off] | (uint32_t)proj.acl[off+1] << 8) >> (bit % 8)) & 511;
        en_acid_off[i] = ac & 15;
        en_acid_oct[i] = ac >> 4 & 3;
        uint16_t mask = 1u << i;
        en_acid_gate = (en_acid_gate & ~mask) | ((ac & 64) ? mask : 0);
        en_acid_acc = (en_acid_acc & ~mask) | ((ac & 128) ? mask : 0);
        en_acid_slide = (en_acid_slide & ~mask) | ((ac & 256) ? mask : 0);
        bit = i * 6; off = bit / 8;
        unsigned cm = ((proj.cml[off] | (uint32_t)(off+1 < sizeof proj.cml ? proj.cml[off+1] : 0) << 8) >> (bit % 8)) & 63;
        en_cm_rung[i] = cm & 15;
        en_cm_lvl[i] = cm >> 4;
    }
    memset((void *)en_played, 0, sizeof en_played);
    memset(pad_held, 0, sizeof pad_held);
    loaded = genre * NPIECES + piece;
    reload_bank = 0;
    invalidate();
}
void mirror_stock(uint8_t view, uint8_t genre, uint8_t piece, uint8_t playing,
                  uint8_t step, const int16_t *parameters, const uint32_t *stats)
{
    if (view >= NVIEWS || genre >= EN_NGENRE || piece >= NPIECES || step >= 16) return;
    int change = reload_bank || loaded != genre * NPIECES + piece;
    if (change) load_piece(genre, piece);
    clock_ms = stats[1];
    if (clock_ms < ui_splash_ms && !playing && view == V_TEMPO)
        boot_card = clock_ms < ui_splash_ms * 17 / 32 ? 1 : 2;
    else if (boot_card) { boot_card = 0; invalidate(); }
    memcpy(metrics, stats, sizeof metrics);
    static const uint32_t saver_ms[] = {0, 60000, 180000, 600000};
    if (change || playing != en_playing) last_activity = clock_ms;
    if (ui.view != view) {
        ui.saver_on = view == V_VIZ && playing && ui.saver > 0 && ui.saver < 4 &&
                      clock_ms - last_activity >= saver_ms[ui.saver];
        ui.viz = ui.saver_on ? VZ_AUTO : saved_viz;
        ui.fx_menu = ui.fx_page = 0;
        ui.keys = 0;
        overlay_until = 0;
        last_activity = clock_ms;
    }
    int old_mode = proj.par[P_MODE], old_root = proj.par[P_ROOT];
    for (int i = 0; i < P_NPARAMS; ++i) {
        int value = clamp_par(i, parameters[i]);
        if (!change && view == ui.view && proj.par[i] != value)
            for (int k = 0; k < 4; ++k)
                if (view_knob(k) == i) {
                    ui.touched = k;
                    ui.touch_until = clock_ms + 1200;
                    ui.tick_until = clock_ms + 90;
                    last_activity = clock_ms;
                }
        proj.par[i] = value;
    }
    if (proj.par[P_MODE] != old_mode || !pool_ok(proj.pool)) proj.pool = EN_MODE_POOL[proj.par[P_MODE]];
    mirror_engine_parameters(proj.par, proj.pool, genre);
    if (change || old_mode != proj.par[P_MODE] || old_root != proj.par[P_ROOT]) {
        int chord[EN_NPAD];
        int n = en_chord_kind(proj.pool, proj.par[P_ROOT], 0, proj.par[P_CHORD], chord);
        en_chord_root = proj.par[P_ROOT];
        en_chord_n = n;
        for (int i = 0; i < EN_NPAD; ++i) en_chord[i] = n ? 60 + chord[i % n] : 60;
    }
    if (view != ui.view || change) { ui.touched = -1; invalidate(); }
    ui.view = view;
    ui.theme = proj.par[P_THEME];
    th = &THEMES[ui.theme < EN_NTHEME ? ui.theme : 0];
    en_playing = playing;
    en_shed_level = stats[10] & 3;
    ui.min_last = stats[39];
    if (playing && last_step != step) {
        if (last_step >= 0) en_bars += (step + 16 - last_step) & 15;
        for (int i = 0; i < EN_NLANE; ++i) en_played[i] &= ~(1u << step);
    }
    last_step = step;
    en_drum_pos = en_cm_pos = step;
    en_acid_len = proj.par[P_AC_LEN];
    en_acid_pos = en_acid_len ? step % en_acid_len : step;
    en_pat_now = en_pat_next = proj.par[P_PATTERN] % EN_NPAT;
    for (int i = 0; i < EN_NLANE; ++i) {
        int len = proj.par[P_LLEN + i];
        en_lane_pos[i] = len > 0 ? step % len : step;
        en_lane_src[i] = en_pat_now;
    }
}
void mirror_note_at(uint8_t channel, uint8_t pitch, uint8_t velocity, uint8_t step)
{
    int part = mirror_midi_part(ui.midi_map, channel, pitch);
    float level = velocity / 127.0f;
    // In JAM, the firmware hands the chosen voice to the keyboard.
    static const int part_for_jam[] = {1,0,3,2};
    if (ui.view == V_JAM && part == part_for_jam[ui.jam_voice & 3]) {
        for (int k = 0; k < NKEYS; ++k) {
            uint8_t notes[4];
            jam_notes(k, notes);
            if (notes[0] == pitch) {
                if (velocity) ui.keys |= 1u << k; else ui.keys &= ~(1u << k);
                break;
            }
        }
    }
    if (part >= 4 && velocity) {
        en_drum_glow[part-4] = level;
        en_played[part-4] |= 1u << step;
    } else if (part == 0) {
        pad_held[pitch] = velocity;
        if (velocity) en_pad_level = level;
        int count = 0;
        for (int i = 0; i < 128 && count < EN_NPAD; ++i)
            if (pad_held[i]) en_chord[count++] = i;
        if (count >= 3) {
            // Compare the held pitch classes with every diatonic chord, retaining the
            // preceding degree on a tie (a pad can omit a note or play an inversion).
            unsigned sounding = 0;
            for (int i = 0; i < count; ++i) sounding |= 1u << (en_chord[i] % 12);
            int scale[12], n = en_scale(proj.pool, scale);
            int best = 99;
            for (int off = 0, previous = en_deg; off < n; ++off) {
                int pc[EN_NPAD], d = (previous + off) % n;
                int tones = en_chord_kind(proj.pool, proj.par[P_ROOT], d, proj.par[P_CHORD], pc);
                unsigned theoretical = 0;
                for (int j = 0; j < tones; ++j) theoretical |= 1u << pc[j];
                int distance = __builtin_popcount(sounding ^ theoretical);
                if (distance < best) {
                    best = distance;
                    en_deg = d;
                    en_chord_root = pc[0];
                }
            }
            en_chord_n = count;
            for (int k = count; k < EN_NPAD; ++k) en_chord[k] = en_chord[k-count];
        }
    } else if (part >= 1 && part <= 3 && velocity) {
        int steps[12], n = en_scale(proj.pool, steps), degree = 0;
        int rel = (pitch + 12 - proj.par[P_ROOT]) % 12;
        while (degree+1 < n && steps[degree+1] <= rel) ++degree;
        int s = step;
        if (part == 1) {
            en_cm_level = level;
            en_cm_note = pitch;
            ++en_cm_count;
            en_cm_rung[s] = degree;
            en_cm_lvl[s] = velocity > 96 ? 3 : 2;
        } else if (part == 2) {
            en_bass_level = level;
            en_bs_hist[s] = EN_BS_MAKE(velocity > 96 ? 2 : 1, degree, 1);
        } else {
            en_acid_level = en_acid_glow = level;
            en_acid_gate |= 1u << s;
            en_acid_off[s] = degree;
        }
    }
}
void mirror_fx_context(uint8_t bank, uint8_t page, uint32_t now)
{
    if (bank >= 4 || page > NFXP) return;
    ui.fx_menu = 1;
    ui.fx_page = page;
    fx_bank = bank;
    overlay_until = now + 1400;
    last_activity = now;
    invalidate();
}
void mirror_section(uint8_t section)
{
    if (section <= EN_SEC_BUILD) en_sec = section;
}
void mirror_cc(uint8_t ch, uint8_t control, uint8_t value)
{
    if (ch == 15 && control == RM_HELLO) {
        rm.on = value != 0;
        remote_until = clock_ms + 1800;
        rm.drawn = 0;
        invalidate();
        return;
    }
    for (int k = 0; k < 4; ++k) {
        if (control != CC_NUM[k]) continue;
        int v = k ? (value * 100 + 63)/127 : ((int)value - 64)*50/(value < 64 ? 64 : 63);
        if (v == ui.fxk[k]) return;
        ui.fxk[k] = v;
        if (ui.view != V_PERF && ui.view != V_VIZ) mirror_fx_context(fx_bank, 0, clock_ms);
        ui.touched = k;
        ui.touch_until = clock_ms + 1200;
        invalidate();
    }
}
// Reproduce fixed upstream states on demand for the hardware comparison.
void mirror_fixture(uint8_t context, uint8_t index, uint32_t ms)
{
    ui.fx_menu = ui.fx_page = fx_bank = ui.help = ui.shift_hint = 0;
    ui.btn = ui.btn_used = ui.saver_on = rm.on = boot_card = 0;
    ui.touched = -1;
    glob.sl_rsv[0] = 0;
    if (context >= 1 && context <= 4) mirror_fx_context(context-1, index, ms);
    else if (context == 5 && index < VZ_N) ui.viz = index;
    else if (context == 6 && index < NB) ui.help = index+1;
    else if (context == 7) { ui.shift_hint = 1; ui.btn = 1u << B_SEL; }
    else if (context == 8) ui.btn = ui.btn_used = 1u << B_GLO;
    else if (context == 9 && index < 4) {
        glob.sl_rsv[0] = 1;
        ui.touched = index;
        ui.touch_until = ms+1200;
    } else if (context == 10) {
        rm.on = 1; rm.link = index != 0; rm.drawn = 0; remote_until = ms+1800;
    } else if (context == 11 && index < 2) boot_card = index+1;
    else if (context == 12) { ui.saver_on = 1; ui.viz = VZ_AUTO; }
    invalidate();
}
int mirror_page(void) { return ui.view; }
void mirror_draw(uint32_t ms)
{
    clock_ms = ms;
    cv_scan = ui.scan & 1;
    ui.frame = (ms / 33u) * 2u;
    if (last_draw >= 0 && (uint32_t)(ms - last_draw) < 1000) {
        float fade = fm_expf(-(float)(uint32_t)(ms-last_draw) / 240.0f);
        en_pad_level *= fade; en_bass_level *= fade; en_cm_level *= fade; en_acid_level *= fade;
        for (int i = 0; i < EN_NDRUM; ++i) en_drum_glow[i] *= fade;
    }
    last_draw = ms;
    if (boot_card) {
        if (boot_card == 1) draw_splash();
        else {
            draw_hyp();
            uint32_t split = ui_splash_ms*17/32;
            unsigned steps = ms >= split && ms < ui_splash_ms ? (ms-split)*17/(ui_splash_ms-split+1) : 0;
            for (unsigned i = 0; i < steps; ++i)
                lcd_fill(8+i*14, SPLASH_STEP_Y, 11, 11, i%4 ? K_PAD : K_ACC);
        }
        return;
    }
    if (rm.on && (int32_t)(remote_until-ms) > 0) {
        if (!rm.drawn) rm_draw();
        return;
    }
    if (rm.on) { rm.on = 0; invalidate(); }
    if (ui.fx_menu && (int32_t)(ms-overlay_until) >= 0) {
        ui.fx_menu = ui.fx_page = 0;
        invalidate();
    }
    if (!ui.saver_on) draw_header();
    draw_main();
    if (!ui.saver_on) draw_knobs();
}
uint32_t mirror_hash(void)
{
    uint32_t hash = 2166136261u;
    for (int i = 0; i < 240*240; ++i) hash = (hash ^ pixels[i]) * 16777619u;
    return hash;
}
