// SPDX-License-Identifier: GPL-3.0-only
#define EN_HOST 1
#include <string.h>
#include "dsp/amb.c"

// The display only consumes the engine's published values and its pure lookup routines.
void mirror_engine_parameters(const int16_t *values, uint16_t scale, uint8_t genre)
{
    memcpy(par, values, sizeof par);
    en_genre(genre);
    pool = scale;
    scale_set();
}

int mirror_midi_part(int map, int channel, int pitch)
{
    const midimap_t *m = &MAPS[(unsigned)map < EN_NMAP ? map : 0];
    for (int i = 0; i < EN_NDRUM; ++i)
        if (channel == m->dch[i] && pitch == m->dn[i]) return 4 + i;
    for (int i = 0; i < 4; ++i)
        if (channel == m->ch[i]) return i;
    return -1;
}

void mirror_voice_names(const uint8_t *packed, int count)
{
    fm_user_n = count >= 0 && count <= EN_NUSER ? count : 0;
    for (int i = 0; i < EN_NUSER; ++i) {
        if (i < fm_user_n) {
            memcpy(fm_user[i], packed + 128*i, 128);
            fm_user_name(i);
        } else EN_CM_SOUND[12 + EN_NFMFACT + i] = "(empty)";
    }
}
