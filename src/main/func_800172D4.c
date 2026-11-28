#include "common.h"

extern void func_80013FFC(s16, f32, s16);
extern s32 bcopy();
extern struct { s32 a; s32 b; } D_80076CF8[];
extern s32 D_800A4480[][0x5B0 / 4];

void func_800172D4(s16 arg0, s16 arg1) {
    s32 v;
    switch (arg1) {
    case 1:
        func_80013FFC(0, 0.25f, 1);
        break;
    case 2:
        func_80013FFC(0, -0.25f, 1);
        break;
    case 3:
        v = D_80076CF8[arg0].b;
        if (v != 0) {
            bcopy(v, D_800A4480[arg0][0], 0x808);
        }
        break;
    case 4:
        v = D_80076CF8[arg0].a;
        if (v != 0) {
            bcopy(v, D_800A4480[arg0][0], 0x808);
        }
        break;
    }
}
