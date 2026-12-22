#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xC];
    s16 unk114;
} Game;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S800BD930;

typedef struct {
    u8 pad0[0x62];
    u16 unk62;
    u8 pad64[0x24];
} Part;

extern s16 D_800457A4;
extern Game D_800A9478;
extern S800BD930 D_800BD930;
extern s32 D_80104CFC;
extern s32 D_801582A8;
extern Part *D_801590DC;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_8010AD10_ovl3 */
s32 func_801091F0_ovl3(void);
s32 func_8010AD10_ovl3(s32);
#endif
s32 func_8010BDF0_ovl3(s32);
s32 func_8010F170_ovl3(void);

void func_8010F194_ovl3(void) {
    switch (D_800457A4) {
    case 0x1A:
    case 0x1B:
        switch (func_801091F0_ovl3()) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
            if ((D_800A9478.unk104 & 0x10000) && D_800A9478.unk114 >= 5) {
                D_80104CFC = func_8010AD10_ovl3(((u32)func_8010BDF0_ovl3(D_800BD930.unk18) >> 8) & 3);
            } else {
                D_80104CFC = func_8010AD10_ovl3(D_800BD930.unk18);
            }
            if (D_80104CFC != 0) {
                D_80104CFC--;
            }
            break;
        case 3:
        case 13:
            D_80104CFC = 5;
            break;
        default:
            D_80104CFC = 0;
            break;
        }
        break;
    case 0x1C:
    case 0x2A:
        D_80104CFC = 5;
        break;
    case 0x1E:
        if (D_801582A8 == 0x5116 || D_801582A8 == 0x5117) {
            D_80104CFC = func_8010F170_ovl3();
        }
        break;
    case 0xB:
        if (D_801590DC[10].unk62 == 0x800) {
            D_80104CFC = func_8010F170_ovl3();
        }
        break;
    default:
        D_80104CFC = 0;
        break;
    }
}
