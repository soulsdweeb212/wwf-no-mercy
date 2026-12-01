#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Unk800A9478;

extern Unk800A9478 D_800A9478;

s32 func_80133B34_ovl3(void) {
    s32 a;
    s32 b;

    if (D_800A9478.unk104 & 0x80) {
        if (D_800A9478.unk104 & 1) {
            a = 6;
            b = 8;
        } else if (D_800A9478.unk104 & 8) {
            a = 8;
            b = 8;
        } else {
            a = 7;
            b = 8;
        }
    } else if (D_800A9478.unk104 & 0x100) {
        if (D_800A9478.unk104 & 1) {
            a = 0xA;
            b = 9;
        } else if (D_800A9478.unk104 & 2) {
            a = 0xB;
            b = 9;
        } else if (D_800A9478.unk104 & 8) {
            a = 0xD;
            b = 8;
        } else {
            a = 0xC;
            b = 8;
        }
    } else if (D_800A9478.unk104 & 0x220) {
        a = 5;
        b = 8;
    } else if (D_800A9478.unk104 & 0x40) {
        a = 9;
        b = 2;
    } else if (D_800A9478.unk104 & 1) {
        a = 0;
        b = 9;
    } else if (D_800A9478.unk104 & 2) {
        a = 1;
        b = 9;
    } else if (D_800A9478.unk104 & 8) {
        a = 3;
        b = 8;
    } else if (D_800A9478.unk104 & 4) {
        a = 2;
        b = 8;
    } else {
        a = 4;
        b = 2;
    }
    return (a << 8) | b;
}
