#include "common.h"

typedef struct S98 {
    char pad0[4];
    s32 state;
    char pad8[4];
    s16 uC;
    char padE[0x48-0xE];
    s32 u48;
    char pad4c[0x68-0x4C];
    f32 f68;
    char pad6c[0x7C-0x6C];
    f32 f7C;
} S98;
typedef struct S8E { char pad[0x14]; s32 u14; s32 u18; } S8E;
extern S98 *D_8015A6F0;
extern S8E *D_8016B8E8;
extern s16 func_800FD934();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4();
#endif

void func_80100398(void) {
    switch (D_8015A6F0->state) {
    case 0:
        if (D_8015A6F0->u48 == 0xF) {
            if (D_8015A6F0->f68 > D_8015A6F0->f7C) {
                D_8015A6F0->uC = func_800FD934();
            } else {
                D_8015A6F0->state = 1;
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    case 1:
        D_8015A6F0->uC = 0x10;
        D_8015A6F0->state = D_8015A6F0->state + 1;
        break;
    case 2:
        if (D_8016B8E8->u14 == 0x38) {
            if (D_8016B8E8->u18 < 4) {
                D_8015A6F0->uC = 0x10;
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    }
}
