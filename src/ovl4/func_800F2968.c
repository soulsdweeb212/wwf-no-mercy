#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
s32 func_800FCEB4(s32);
#endif
s32 func_800FCEFC(s32);
s32 func_8012E040(s32);
extern s16 D_801453B4[4];
extern s16 D_801453BC[2];
extern s16 D_801453C0[];
extern s8 D_80159980;
extern u8 *D_8015A6F0;
extern u8 *D_8016B8E8;
#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

void func_800F2968(s32 arg0) {
    s32 a2, i, a0;
    u8 *base;

    if ((F(D_8015A6F0, u16, 0x82) & 0x101) && !(F(D_8016B8E8, u8, 0xEF) & 1)
        && (F(SLOT_PTR(u8, F(D_8016B8E8, SLOT_OF(u8), 0x2E4)), s32, 0x38) & 0x1800000)) {
        a2 = 0;
        for (i = 0, base = SLOT_PTR(u8, F(D_8015A6F0, SLOT_OF(u8), 0x88)); i < 4; i++) {
            if (F(base + D_801453B4[i] * 0x24, u32, 0x20) & 0x8000) {
                a2 += 1;
                break;
            }
        }
        base = SLOT_PTR(u8, F(D_8015A6F0, SLOT_OF(u8), 0x88));
        for (i = 0; i < 2; i++) {
            if (F(base + D_801453BC[i] * 0x24, u32, 0x20) & 0x8000) {
                a2 += 2;
                break;
            }
        }
        switch (a2) {
        case 0:
            a0 = D_801453C0[D_80159980];
            break;
        case 1:
            a0 = 0x320;
            break;
        case 2:
            a0 = 0xC8;
            break;
        case 3:
            a0 = 0x1F4;
            break;
        default:
            return;
        }
        if (func_8012E040(a0)) {
            if (arg0 & 2) {
                func_800FCEFC(0xA);
                return;
            }
            a0 = 0xA;
        } else {
            a0 = 3;
        }
    } else {
        a0 = 0xA;
    }
    func_800FCEB4(a0);
}
