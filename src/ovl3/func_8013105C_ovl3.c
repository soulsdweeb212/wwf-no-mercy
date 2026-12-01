#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s8 unk4;
    u8 unk5;
    s8 unk6;
    s8 unk7;
} Res;

typedef struct {
    u8 pad0[8];
    Res unk8[10];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x30];
    s32 unk30;
} Unk800A10E4;

extern Unk800A84F0 D_800A84F0;
extern Unk800A10E4 D_800A10E4;

s32 func_8013105C_ovl3(s32 arg0) {
    s32 n;

    if (arg0 == 0) {
        return -1;
    }
    n = D_800A10E4.unk30;
    do {
        if (arg0 < 0) {
            n--;
            if (n < 0) {
                n = 9;
            }
        } else {
            n++;
            if (n >= 10) {
                n = 0;
            }
        }
    } while (D_800A84F0.unk8[n].unk6 < 0 || D_800A84F0.unk8[n].unk7 < 0);
    return n;
}
