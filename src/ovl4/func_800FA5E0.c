#include "common.h"

typedef struct P { u8 pad0[0x48]; s32 f48; s16 f4C; u8 pad4e[0x12]; f32 f60; u8 pad64[0x1E]; u16 f82; u8 pad84[4]; SLOT_OF(u8) f88; } P;
extern P *D_8015A6F0;
extern s16 D_80145864[];
extern s8 D_8016B93C;
extern f64 D_8014F308;
extern f64 D_8014F310;
extern f64 D_8014F318;
extern void func_800FCEB4(s32);
extern s32 func_8012E040(s32);

s32 func_800FA5E0(void) {
    s32 v;
    if (D_8015A6F0->f48 == 0x13) {
        func_800FCEB4(0x37);
        return 1;
    }
    if (D_8014F308 < D_8015A6F0->f60 && func_8012E040(0x258)) {
        if (func_8012E040(D_80145864[D_8016B93C])) {
            func_800FCEB4(0xA);
            return 1;
        }
    }
    if (D_8015A6F0->f4C >= 100) {
        v = func_8012E040(0x1F4) ? 9 : 6;
    }
    if (D_8015A6F0->f4C < 100) {
        if ((D_8015A6F0->f82 & 1) && func_8012E040(0xFA)) {
            u8 *t = SLOT_PTR(u8, D_8015A6F0->f88);
            if (*(u32 *)(t + 0x1B20) & 0x8000) { func_800FCEB4(0xB); return 1; }
            if (*(u32 *)(t + 0x1B68) & 0x8000) { func_800FCEB4(0xC); return 1; }
            if (*(u32 *)(t + 0x1BB0) & 0x8000) { func_800FCEB4(0xD); return 1; }
            if (*(u32 *)(t + 0x1BF8) & 0x8000) { func_800FCEB4(0xE); return 1; }
        }
        v = func_8012E040(0x384) ? 9 : 6;
    }
    switch (v) {
    case 6:
        if (D_8014F310 < D_8015A6F0->f60) {
            func_800FCEB4(0x30);
            return 1;
        }
        func_800FCEB4(6);
        return 0;
    case 9:
        if (D_8014F318 < D_8015A6F0->f60) {
            func_800FCEB4(0x30);
        } else {
            func_800FCEB4(9);
        }
        return 1;
    default:
        return 0;
    }
}
