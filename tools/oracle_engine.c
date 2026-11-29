// Set a stopped synth's read-only lookup state, without advancing the audio interrupt.
#include "dsp/amb.c"
void oracle_engine(const int16_t *values, uint16_t scale, int g)
{
    for (int i = 0; i < P_NPARAMS; ++i) par[i] = values[i];
    pool = scale;
    en_genre(g);
    scale_set();
}
