#include "common.h"

extern u8 D_80067C60[];
typedef struct { u8 pad[0x50]; s32 a; s32 b; } E58;
extern E58 *D_8009EDD8;
s32 func_80007E40(u8 c, s32 unused);

u8 *func_80007E7C(u8 *dst, u8 *src, s32 n);

E58 *func_80008110(s32 a, s32 b) {
    E58 *p = D_8009EDD8;
    s32 i = 0;
    for (; i < 40; i++, p++) {
        if (p->a == a && p->b == b) return p;
    }
    i = 0;
    p = D_8009EDD8;
    for (; i < 40; i++, p++) {
        if (p->a == 0) return p;
    }
    return 0;
}

