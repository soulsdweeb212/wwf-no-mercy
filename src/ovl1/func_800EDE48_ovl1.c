#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u16 unkC[8][4];
#ifdef TARGET_PC
    /* PC: rows 0 to 3 only (func_800ED820_ovl1 returns 0 to 3): this third table of 4 x 4 ends at +0x6C, where
     * overlay 4's fields of D_8009FDEC begin (func_80113E30's view), and D_8009FDEC itself ends at +0x84. */
    u16 unk4C[4][4];
#else
    u16 unk4C[8][4];
#endif
} S8009FDEC;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

s32 func_800ED820_ovl1(void);
extern S8009FDEC D_8009FDEC;
extern S800A10E4 D_800A10E4;

s32 func_800EDE48_ovl1(u32 arg0) {
    s32 res = 1;
    s32 n;
    s32 r;
    s32 i;
    u16 *p;

    r = func_800ED820_ovl1();
    for (i = 0; i < 4; i++) {
    }
    if (arg0 & 0x400) {
        p = D_8009FDEC.unk4C[r];
    } else {
        p = D_8009FDEC.unkC[r];
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (D_800A10E4.unk8 & (0x10 << i)) {
            n += p[i];
        }
    }
    if (!(arg0 & 0x800)) {
        for (i = 0; i < 4; i++) {
            if (D_800A10E4.unk8 & (0x10 << i)) {
                if (p[i] < n) {
                    n = p[i];
                }
            }
        }
    }
    switch (arg0 & 0x300) {
    case 0x100:
        if (n != 0) {
            res = -1;
        }
        break;
    case 0x200:
        if (n >= 5) {
            res = -1;
        }
        break;
    case 0x300:
        if (n >= 10) {
            res = -1;
        }
        break;
    default:
        if (n == 0) {
            res = -1;
        }
        break;
    }
    return res;
}
