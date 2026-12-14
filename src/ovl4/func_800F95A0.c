#include "common.h"

extern s32 func_8012E040(s32);
extern s32 func_8012E0DC(s32);
extern s32 func_8012E294(s32, s32);
extern s16 D_8014581C[];
extern char *D_80159618;
extern char *D_8015A6F0;

s32 func_800F95A0(void) {
    s32 idx;
    s32 d;
    s32 fl;
    if (*(u16 *)(D_80159618 + 0x80) & 8) {
        d = func_8012E0DC(func_8012E294(*(s32 *)(D_8015A6F0 + 0x64), *(s32 *)(D_80159618 + 0x10C)));
        if (*(u16 *)(D_80159618 + 0x8A) & 1) {
            if (d < 0x400) {
                idx = (-((*(u16 *)(D_80159618 + 0x80) & 0x10) != 0) & 7) | 3;
            } else {
                idx = (-((*(u16 *)(D_80159618 + 0x80) & 0x10) != 0) & 5) | 1;
            }
        } else if (d < 0x400) {
            idx = (*(u16 *)(D_80159618 + 0x80) >> 2) & 4;
        } else {
            idx = (-((*(u16 *)(D_80159618 + 0x80) & 0x10) != 0) & 6) | 2;
        }
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
        fl = *(s32 *)(SLOT_PTR(char, *(u32 *)(D_8015A6F0 + 0x88)) + D_8014581C[idx] * 0x24 + 0x20);
#else
        fl = *(s32 *)(*(char **)(D_8015A6F0 + 0x88) + D_8014581C[idx] * 0x24 + 0x20);
#endif
        if (fl & 0x200) {
            if (func_8012E040((fl & 0x8000) ? 0x3E8 : 0x1F4) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
