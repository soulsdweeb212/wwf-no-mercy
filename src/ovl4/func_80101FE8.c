#include "common.h"

typedef struct { u8 p0[0x14]; s32 f14; u8 p1[0x82 - 0x18]; u16 f82; u8 p2[0x9E - 0x84]; s16 f9e; s16 fa0; u8 p3[0xF1 - 0xA2]; u8 ff1; u8 p4[0x358 - 0xF2]; } Ent;
extern u32 D_80097EC0;
extern Ent *D_80159618;
extern Ent *D_8016B8E8;
extern Ent *D_8016B8EC;
extern Ent *D_8016B92C;
extern s32 func_801022F0(s32);

s32 func_80101FE8(void) {
    s32 i;
    Ent *e;
    s16 v;
    s32 t;
    if (D_8016B8E8->f82 & 1) {
        if (D_80097EC0 & 0x1000) return 0;
        if (D_80097EC0 & 0x2000) {
            if (!(D_8016B92C->f82 & 1)) return 0;
            if (D_8016B92C->f14 != 1) return 0;
        }
        i = 0;
        if (D_80097EC0 & 0xC000) {
            e = D_8016B8EC;
            do {
                if (e->fa0 == -1 ||
                    (v = e->f9e) == D_8016B8E8->f9e ||
                    v == D_80159618->f9e ||
                    (t = e->f14) == 0xA3 ||
                    (e->ff1 & 1) ||
                    t != 1 ||
                    !(e->f82 & 1)) {
                    i++;
                    e++;
                } else break;
            } while (i < 4);
            if (i == 4) return 0;
        }
        if (func_801022F0(1)) return 1;
    }
    return 0;
}
