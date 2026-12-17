#include "common.h"

s32 func_8003A850(void *, s32, s32, u8 *, u8 *, s32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E4E1C_ovl1 */
s32 func_800E4E1C_ovl1(void);
#endif
s32 func_800E5324_ovl1(s32);
extern u8 D_800457B4;
extern u8 D_800F5E54[];
extern u8 D_800F5E64[];
extern u8 D_80104B60[];
extern s32 D_80104BC8;
extern s32 D_80104BCC;
extern s32 D_80106658;

#ifdef TARGET_PC
/* PC: the N64 calls func_800E4E1C_ovl1 without naming an argument and passes it channel, left in a0 (asm: channel is
 * copied to s0 in the jal's delay slot and a0 is not written before it). The PC passes it by name. */
s32 func_800E4E6C_ovl1(s32 channel) {
    D_80106658 = 0;
    D_80104BC8 = func_800E4E1C_ovl1(channel);
    if (D_80104BC8 == 0) {
        D_80104BC8 = func_8003A850(D_80104B60, 0x3738, 0x4E573445, D_800F5E54, D_800F5E64, &D_80104BCC);
        if (D_80104BC8 == 2) {
            D_800457B4 = 0xFF;
            D_80106658 |= 1;
            D_80104BC8 = func_800E5324_ovl1(channel);
            if (D_80104BC8 == 0) {
                D_800457B4 = channel;
                D_80104BC8 = func_8003A850(D_80104B60, 0x3738, 0x4E573445, D_800F5E54, D_800F5E64, &D_80104BCC);
            }
        }
    }
    return D_80104BC8;
}
#else
s32 func_800E4E6C_ovl1(s32 arg0) {
    D_80106658 = 0;
    D_80104BC8 = func_800E4E1C_ovl1();
    if (D_80104BC8 == 0) {
        D_80104BC8 = func_8003A850(D_80104B60, 0x3738, 0x4E573445, D_800F5E54, D_800F5E64, &D_80104BCC);
        if (D_80104BC8 == 2) {
            D_800457B4 = 0xFF;
            D_80106658 |= 1;
            D_80104BC8 = func_800E5324_ovl1(arg0);
            if (D_80104BC8 == 0) {
                D_800457B4 = arg0;
                D_80104BC8 = func_8003A850(D_80104B60, 0x3738, 0x4E573445, D_800F5E54, D_800F5E64, &D_80104BCC);
            }
        }
    }
    return D_80104BC8;
}
#endif
