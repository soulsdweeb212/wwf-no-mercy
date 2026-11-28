#include "common.h"

typedef struct { s32 v; u8 pad[0xB0]; } E14;
extern E14 D_8016AE14[];
extern u8 D_8014E0D8[][5];
void func_80017780(s16, u8);
u8 func_801445F8(u32 a, s32 b, s32 c) {
    u8 t = D_8014E0D8[D_8016AE14[b].v][c];
    func_80017780(a < 4 ? a : 0, t);
    return t;
}

extern s8 D_8014E0AC[];
s32 func_80144098(void *, s32);
void func_80144260(u8 *a) {
    s8 *p;
    s32 r;
    if (D_8014E0AC[0] != -1) {
        p = D_8014E0AC;
        do {
            r = func_80144098(a + *p * 12 + 0x114, 0);
            p++;
            if (r != -1) {
                func_801445F8(*(s16 *)(a + 0x9E), r, 3);
                return;
            }
        } while (*p != 0);
    }
}

typedef struct { s32 a, b, c; u8 pad[0x4A]; s16 h56; u8 pad2[0x28]; u8 f80; u8 p81[5]; s16 h86; } S;
typedef struct { u8 pad[0x14]; s32 v; } T;
extern S *D_8015A6F0;
extern T *D_80159618;
void func_800FD0F0(s32 a, s16 b) {
    D_8015A6F0->a = a;
    D_8015A6F0->h86 = b;
    D_8015A6F0->b = 0;
    D_8015A6F0->c = 0;
    D_8015A6F0->h56 = D_80159618->v;
    D_8015A6F0->f80 &= 0xFC;
}
