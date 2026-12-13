#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0xB0];
    s16 unkCC;
    char padCE[0x1B];
    u8 unkE9;
} Man;

extern s32 D_80097EC0;
extern s32 D_800A9950;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
s32 func_801381E0(Man *);

s32 func_801380F8(Man *man) {
    if (man->unk14 == 1) {
        if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40) && func_801381E0(man) != 0) {
            func_800EB6D4(man, 0x95);
            return 1;
        }
        return 0;
    }
    if ((D_80097EC0 & 0x2000) && !(man->unkE9 & 0x10)) {
        if (man->unkE9 & 0x20) {
            if (man->unkCC != 0) {
                return 0;
            }
        } else if (man->unkCC != 2) {
            return 0;
        }
        func_800EB6D4(man, 0x95);
        man->unk18 = 2;
        return 1;
    }
    return 0;
}
