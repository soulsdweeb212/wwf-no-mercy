#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

extern S800A9478 D_800A9478;
#ifdef TARGET_PC
/* PC: D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif
extern s32 D_8015CD60[4];

void func_80109BAC_ovl2(void) {
    s32 i;
    s32 n;
    s32 a; /* never set: a and b are read uninitialised */
    s32 b;
    s32 *p;
    s32 *q;

    D_8015CD60[0] = D_8015CD60[1] = D_8015CD60[2] = D_8015CD60[3] = 0;
    if (!(D_800A9478.unk104 & 0x100000)) {
        if (D_800AA084 >= 7 && D_800AA084 < 10) {
            D_8015CD60[0] = ((D_800AA084 + 0x11) & 0x1F) << 8;
            if (D_800AA084 >= 8) {
                D_8015CD60[1] = D_8015CD60[0];
            }
        } else if (D_800A9478.unk104 & 2) {
            q = &D_8015CD60[1];
            for (i = 0; i < 4; i += 2) {
                if (a >= 0 && b >= 0) {
                    D_8015CD60[i] = q[i] = ((a + 1) & 0x1F) << 8;
                }
            }
        } else {
            if (D_800A9478.unk104 & 1) {
                n = 2;
            } else if (D_800A9478.unk104 & 4) {
                n = 3;
            } else {
                n = 4;
            }
            p = D_8015CD60;
            for (i = 0; i < n; i++) {
                if (a >= 0) {
                    p[i] = ((a + 1) & 0x1F) << 8;
                }
            }
        }
    }
}
