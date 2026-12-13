#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x66];
    u16 unk82;
    char pad84[0x10];
    u16 unk94;
    char pad96[0x5B];
    u8 unkF1;
    char padF2[0x266];
} Man;                          /* 0x358 */
extern Man D_80159990[];
extern s32 D_80097EC0;
extern s32 D_800A9950;
s32 func_8012E040(s32);
s32 func_8011D5D0(s32, s32);
s32 func_800EE064(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif

void func_8011D400(void) {
    s32 i;

    if ((D_80097EC0 & 0x1000) && (D_800A9950 & 0x200)) {
        if (func_8012E040(500) != 0) {
            if (func_8011D5D0(2, 0) != 0) {
                return;
            }
            if (func_8011D5D0(3, 1) != 0) {
                return;
            }
        } else {
            if (func_8011D5D0(3, 1) != 0) {
                return;
            }
            if (func_8011D5D0(2, 0) != 0) {
                return;
            }
        }
    }
    if ((D_80097EC0 & 0x20000) && func_8011D5D0(3, 2) != 0) {
        return;
    }
    if ((D_80097EC0 & 0x4000) && func_800EE064() == 0) {
        for (i = 0; i < 4; i++) {
            if ((D_80159990[i].unkF1 & 1) && (D_80159990[i].unk82 & 4)) {
                if (D_80159990[i].unk14 == 1 || D_80159990[i].unk14 == 0x31) {
                    D_80159990[i].unkF1 &= ~1;
                    D_80159990[i].unk94 &= ~1;
                    func_800EB6D4(&D_80159990[i], 0xA3);
                    if (!(D_800A9950 & 0x40000)) {
                        D_80159990[i].unk18 = 4;
                    }
                }
            }
        }
    }
}
