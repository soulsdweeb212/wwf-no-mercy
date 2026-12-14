#include "common.h"

typedef struct { u8 pad0[0x20]; s32 f20; u8 pad1[0x1E]; s16 f42; u8 pad2[0x10]; s16 f54; u8 pad3[0xA]; f32 f60; u8 pad4[0x1E]; u16 f82; } A;
typedef struct { u8 pad0[0xE9]; u8 fE9; u8 padA[5]; u8 fEF; u8 padB[0x1F4]; SLOT_OF(u8) f2E4; } B;
extern s16 D_80145360[], D_8014536C[], D_80145378[];
extern f32 D_80145384[];
extern f64 D_8014EDF8;
extern A *D_8015A6F0;
extern B *D_8016B8E8;
extern s8 D_8016B93C, D_8016B9E0;
extern s32 func_8012E040(s32);
extern s8 func_800F0E0C(s32, s32);
extern void func_800FCEB4(s32);

s32 func_800F2428(void) {
    if (!func_8012E040(D_8015A6F0->f20)) return 0;
    if ((D_8015A6F0->f82 & 0x100) && D_8015A6F0->f42 != D_8015A6F0->f54 && D_8015A6F0->f60 > D_8014EDF8) {
        if (!(D_8016B8E8->fEF & 1)) {
            if (func_8012E040((s16)(D_8014536C[D_8016B9E0] * D_80145384[((s8 *)SLOT_PTR(u8, D_8016B8E8->f2E4))[6]]))) {
                func_800FCEB4(0x65);
                return 1;
            }
        }
        if (func_8012E040(D_80145378[D_8016B9E0]) && !func_800F0E0C(0x23, 5) && !func_800F0E0C(0x24, 5)) {
            func_800FCEB4(func_8012E040(0x1F4) ? 0x21 : 0x22);
            return 1;
        }
    }
    if (D_8016B8E8->fE9 & 3) return 0;
    if (!func_8012E040(D_80145360[D_8016B93C])) return 0;
    if (func_8012E040(0xFA)) func_800FCEB4(0x29);
    else func_800FCEB4(0x2D);
    return 1;
}
