#include "common.h"

typedef struct {
    u8 pad0[0x11];
    u8 unk11;
    u8 unk12;
} S80097EC0;

typedef struct {
    u8 pad0[5];
    u8 unk5;
    u8 unk6;
    u8 pad7[0x75];
    s32 unk7C;
} S8009FDEC;

s32 func_800ECCF4_ovl1(s32);
s32 func_800ED860_ovl1(s32);
s32 func_800ED91C_ovl1(s32);
extern S80097EC0 D_80097EC0;
extern S8009FDEC D_8009FDEC;
#ifdef TARGET_PC
/* PC: D_800A10EC is the s32 at +8 of D_800A10E4, the only variable there (docs/port.md, "Names inside other objects").
 */
extern s32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
#else
extern s32 D_800A10EC;
#endif

s32 func_800ED958_ovl1(u32 arg0, s32 arg1) {
    s32 r = 1;

    switch (arg0) {
    case 1:
        if (func_800ED860_ovl1(arg1) == 1) {
            r = -1;
        }
        break;
    case 2:
        if (func_800ED860_ovl1(arg1) == 2) {
            r = -1;
        }
        break;
    case 4:
        if (func_800ED860_ovl1(arg1) != 2) {
            r = -1;
        }
        break;
    case 5:
        if (func_800ED91C_ovl1(arg1) != 2) {
            r = -1;
        }
        break;
    case 6:
        if (func_800ED91C_ovl1(arg1) == 2 && (D_800A10EC & 0xA0000)) {
            r = -1;
        }
        break;
    case 0x100000:
        if (D_800A10EC & 1) {
            r = -1;
        }
        break;
    case 0x200000:
        if (D_800A10EC & 0x10) {
            r = -1;
        }
        break;
    case 0x400000:
        if (D_800A10EC & 2) {
            r = -1;
        }
        break;
    case 0x800000:
        if (D_800A10EC & 4) {
            r = -1;
        }
        break;
    case 0x1000000:
        if (D_800A10EC & 0x40) {
            r = -1;
        }
        break;
    case 0x1000:
        if (D_8009FDEC.unk6 < 3) {
            r = -1;
        }
        break;
    case 0x2000:
        if (D_8009FDEC.unk6 < 5) {
            r = -1;
        }
        break;
    case 0x40000000:
        if (func_800ECCF4_ovl1(D_80097EC0.unk11) == 100) {
            r = -1;
        }
        break;
    case 0x80000000:
        if (func_800ECCF4_ovl1(D_80097EC0.unk11) != 100) {
            r = -1;
        }
        break;
    case 0x10000000:
        if (D_8009FDEC.unk5 == 0x17) {
            r = -1;
        }
        break;
    case 0x20000000:
        if (D_800A10EC & 0x4000) {
            r = -1;
        }
        break;
    case 0x2000000:
        if (((D_800A10EC & 0x10) && (D_8009FDEC.unk7C & 4)) || ((D_800A10EC & 0x20) && (D_8009FDEC.unk7C & 8)) ||
            ((D_800A10EC & 0x40) && (D_8009FDEC.unk7C & 0x10)) || ((D_800A10EC & 0x80) && (D_8009FDEC.unk7C & 0x20))) {
            r = -1;
        }
        break;
    case 0x4000000:
        if (D_8009FDEC.unk7C & 0x40) {
            r = -1;
        }
        break;
    case 0x10000:
        if (D_80097EC0.unk12 == 0) {
            r = -1;
        }
        break;
    case 0x20000:
        if (D_80097EC0.unk12 == 1) {
            r = -1;
        }
        break;
    case 0x30000:
        if (D_80097EC0.unk12 == 2) {
            r = -1;
        }
        break;
    case 0x40000:
        if (D_80097EC0.unk12 == 3) {
            r = -1;
        }
        break;
    }
    return r;
}
