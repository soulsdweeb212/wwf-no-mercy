#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u8 pad62[0x26];
} Part;

extern Part *D_8015898C;
extern s8 D_80158156;
extern u8 D_800A946F;
extern s16 D_8015897C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 */
u8 func_800D9AB0_ovl1(s32, s16, s16);
#endif

void func_8012D614_ovl3(void) {
    Part *p = D_8015898C;
    s32 n = 0;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_800D9AB0_ovl1(7, i, 0)) {
            p->unk60 = i + 0x6500;
            p->unk4A &= 0xFFF0;
            p++;
            n++;
        }
    }
    if (n < 10) {
        for (i = n; i < 10; i++, p++) {
            p->unk4A |= 1;
        }
    }
    i = (D_80158156 < 0) ? D_800A946F : D_80158156;
    if (i == 9) {
        i -= (func_800D9AB0_ovl1(7, 8, 0) == 0);
    }
    D_8015897C = i;
}
