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
extern s32 D_80133B94;
extern s32 D_8015CD60[4];

void func_80109CDC_ovl2(void) {
    s32 v;
    s32 n;

    D_8015CD60[0] = D_8015CD60[1] = D_8015CD60[2] = D_8015CD60[3] = 0;
    if (!(D_800A9478.unk104 & 0x100000)) {
        if (D_800AA084 >= 7 && D_800AA084 < 10) {
            v = D_8015CD60[D_80133B94] = ((D_800AA084 + 0x11) & 0x1F) << 8;
            if (D_800AA084 >= 8) {
                D_8015CD60[D_80133B94 + 1] = v;
            }
        } else if (D_800AA084 >= 0 && D_800AA084 < 0x17) {
            v = D_8015CD60[D_80133B94] = 0x100;
            if (D_800A9478.unk104 & 2) {
                D_8015CD60[D_80133B94 + 1] = v;
            }
        }
    }
}
