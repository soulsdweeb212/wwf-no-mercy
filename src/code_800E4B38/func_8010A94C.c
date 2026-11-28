#include "common.h"

typedef struct { char pad[0x52]; s16 f52; } A;
extern u32 D_80097EC0;
extern u32 D_800A9950;
extern struct { char pad[0x9E]; u16 f9E; } *D_80159618;
extern A *D_8015A6F0;
extern struct { char pad[0x82]; u16 f82; } *D_8016B720;
extern struct { char pad[0x82]; u16 f82; } *D_8016B92C;

s32 func_8010A94C(void) {
    if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40)) {
        if ((!(D_80159618->f9E & 2) && D_8015A6F0->f52 == 2) ||
            ((D_80159618->f9E & 2) && D_8015A6F0->f52 == 0)) {
            if (D_8016B92C->f82 & D_8016B720->f82 & 2) return 1;
        }
    }
    return 0;
}
