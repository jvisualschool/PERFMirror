// Build against the official PERF-1 v1.1.0 checkout. Its LCD simulator and
// its render functions supply the expected pixels; this TU contains no ESP32 code.
#define main perf_scenario_main
#include "host/amb_host.c"
#undef main

// One stopped, untouched factory piece, no flash objects, USB connected.
// Page changes are the only input across the sweep.
int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    FILE *f = fopen(argv[1], "wb");
    if (!f) return 2;
    const int genre = 0, piece = 0;
    memset(store_len, -1, sizeof store_len);
    proj.genre = genre;
    image_load(genre);
    take(piece);
    memcpy(proj.par, proj.slot[piece].par, sizeof proj.par);
    ui.sl_pos = (uint8_t)sl_find();
    ui.touched = ui.pat_key = ui.smp_cur = -1;
    ui.gr_all = ui.mood = 50;
    ui.jam_oct = 2;
    ui.scene_quant = ui.dj_len = ui.dj_break = ui.dj_fillon = ui.smp_gap = 1;
    ui.gx_pat = GX_PRE[0].pat;
    for (int i = 0; i < EN_NFXS; ++i) ui.fxs[i] = EN_FXS_DEF[i];
    uint8_t fx[PX_NFX];
    project_fx_get(fx);
    for (int i = 0; i < PX_NFX; ++i) ui.fxs[PX_FXS[i]] = fx[i];
    ui.theme = proj.par[P_THEME];
    th = &THEMES[ui.theme];
    host_usb = 1;
    host_batt = 0xffffffffu;
    en_playing = 0;
    en_bs_pos = en_prog_pos = en_walk_next = -1;
    en_acid_len = proj.par[P_AC_LEN];
    extern void oracle_engine(const int16_t *, uint16_t, int);
    oracle_engine(proj.par, proj.pool, genre);
    int pc[EN_NPAD], count = en_chord_kind(proj.pool, proj.par[P_ROOT], 0, proj.par[P_CHORD], pc);
    en_chord_root = proj.par[P_ROOT];
    en_chord_n = count;
    for (int i = 0; i < EN_NPAD; ++i) en_chord[i] = 60 + pc[i % count];
    en_pat_now = en_pat_next = proj.par[P_PATTERN];
    for (int i = 0; i < EN_NLANE; ++i) en_lane_src[i] = en_pat_now;
    for (int test = 0; test < NVIEWS + 4 + NFXP + VZ_N + NB + 11; ++test) {
        unsigned page = test < NVIEWS ? test : test >= NVIEWS+4+NFXP ? V_VIZ : V_TEMPO;
        uint8_t context[2] = {0,0};
        if (test >= NVIEWS && test < NVIEWS+4) context[0] = 1 + test-NVIEWS;
        else if (test >= NVIEWS+4 && test < NVIEWS+4+NFXP) {
            context[0] = 1;
            context[1] = 1 + test-NVIEWS-4;
        } else if (test >= NVIEWS+4+NFXP && test < NVIEWS+4+NFXP+VZ_N) {
            context[0] = 5;
            context[1] = test-NVIEWS-4-NFXP;
        }
        int special = test-(NVIEWS+4+NFXP+VZ_N);
        if (special >= 0) {
            page = V_TEMPO;
            if (special < NB) { context[0] = 6; context[1] = special; }
            else if (special == NB) context[0] = 7;
            else if (special == NB+1) context[0] = 8;
            else if (special < NB+6) { context[0] = 9; context[1] = special-NB-2; }
            else if (special < NB+8) { context[0] = 10; context[1] = special-NB-6; }
            else if (special < NB+10) { context[0] = 11; context[1] = special-NB-8; }
            else { context[0] = 12; page = V_VIZ; }
        }
        uint32_t words[40] = {0};
        now_ms = (160u + 16u * test)*33u;
        ui.frame = (now_ms / 33u) * 2u;
        ui.view = page;
        ui.fx_menu = context[0] >= 1 && context[0] <= 4;
        fx_bank = ui.fx_menu ? context[0]-1 : 0;
        ui.fx_page = ui.fx_menu ? context[1] : 0;
        if (context[0] == 5) ui.viz = context[1];
        ui.help = context[0] == 6 ? context[1]+1 : 0;
        ui.shift_hint = context[0] == 7;
        ui.btn = ui.shift_hint ? 1u << B_SEL : context[0] == 8 ? 1u << B_GLO : 0;
        ui.btn_used = context[0] == 8 ? ui.btn : 0;
        glob.sl_rsv[0] = context[0] == 9;
        ui.touched = glob.sl_rsv[0] ? context[1] : -1;
        if (glob.sl_rsv[0]) ui.touch_until = now_ms+1200;
        ui.saver_on = context[0] == 12;
        if (ui.saver_on) ui.viz = VZ_AUTO;
        memset(ui.sig, 0, sizeof ui.sig);
        cv_rows_reset();
        if (context[0] == 10) {
            rm.link = context[1];
            rm_draw();
        } else if (context[0] == 11) {
            if (context[1]) draw_hyp(); else draw_splash();
        } else {
            if (!ui.saver_on) draw_header();
            draw_main();
            if (!ui.saver_on) draw_knobs();
        }
        words[1] = now_ms;
        words[11] = page << 1;
        words[34] = host_batt;
        const uint8_t prefix[5] = {page,genre,piece,0,0};
        uint32_t hash = 2166136261u;
        for (int i = 0; i < 240*240; ++i) hash = (hash ^ swap16(fb[i])) * 16777619u;
        fwrite(prefix, 1, 5, f);
        fwrite(words, 1, sizeof words, f);
        fwrite(proj.par, 1, sizeof proj.par, f);
        fwrite(context, 1, 2, f);
        fwrite(&hash, 1, sizeof hash, f);
        if (getenv("PERF_SHOTS")) {
            char filename[512];
            snprintf(filename, sizeof filename, "%s/%02u.png", getenv("PERF_SHOTS"), test);
            // the host writer takes a full path
            png_write(filename);
        }
    }
    return fclose(f) != 0;
}
