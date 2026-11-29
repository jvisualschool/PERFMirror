#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "PerfDisplay.h"
static int check(int argc, char **argv)
{
    if (argc != 2) return 2;
    FILE *f = fopen(argv[1],"rb");
    if (!f) return 2;
    static uint16_t pixels[240*240];
    mirror_begin(pixels);
    int failed = 0;
    for (unsigned i = 0; i < 120; ++i) {
        uint8_t status[5], context[2];
        uint32_t words[40], want;
        int16_t params[176];
        if (fread(status,1,sizeof status,f) != sizeof status ||
            fread(words,1,sizeof words,f) != sizeof words ||
            fread(params,1,sizeof params,f) != sizeof params || fread(context,2,1,f) != 1 || fread(&want,4,1,f) != 1) return 2;
        mirror_stock(status[0],status[1],status[2],status[3],status[4],params,words);
        mirror_fixture(context[0],context[1],words[1]);
        mirror_draw(words[1]);
        const uint32_t got = mirror_hash();
        if (want != got) {
            fprintf(stderr, "page %02u expected %08x got %08x\n",i,want,got);
            ++failed;
        }
        if (getenv("PERF_SHOTS")) {
            char name[512];
            snprintf(name,sizeof name,"%s/%02u.rgb565",getenv("PERF_SHOTS"),i);
            FILE *out = fopen(name,"wb");
            if (!out) return 2;
            fwrite(pixels,sizeof pixels,1,out);
            fclose(out);
        }
    }
    fclose(f);
    return failed != 0;
}

int main(int argc, char **argv)
{
    if (check(argc, argv) || check(argc, argv)) return 1;
    puts("120 reference frames match, including a second session after disconnect.");
    return 0;
}
