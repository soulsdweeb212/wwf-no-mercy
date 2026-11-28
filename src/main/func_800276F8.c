#include "common.h"

typedef struct Ent { u8 p0[4]; s32 f4; u8 p8[0x70]; s32 f78; u8 p7c[0x13C - 0x7C]; } Ent;
extern s32 D_8008D284;
extern Ent *D_8008D28C;

s32 func_800276F8(s32 arg0) {
    s32 i, n;
    Ent *e;
    n = 0;
    e = D_8008D28C;
    for (i = 0; i < D_8008D284; i++) {
        if (e->f4 != 0) {
            if (e->f78 != 0) {
                if (arg0 & 1) goto inc;
            } else if (arg0 & 2) {
inc:
                n++;
            }
        }
        e++;
    }
    return n;
}
