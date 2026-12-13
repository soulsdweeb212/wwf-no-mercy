#include "common.h"

typedef struct S54 {
    char pad0[4];
    s32 state;
    char pad8[4];
    u16 uC;
    char pad[2];
    u16 u10;
    char pad12[0x24-0x12];
    s32 u24;
    char pad28[0x48-0x28];
    s32 u48;
    char pad4c[0x6C-0x4C];
    f32 f6C[1];
} S54;
typedef struct S18 { char pad[0xCC]; s16 idx; } S18;
extern u16 D_8014D258[];
extern f64 D_801501A8;
extern S18 *D_80159618;
extern char D_80159674[];
extern S54 *D_8015A6F0;
extern char D_8016B9C0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 and func_8012E1E4 */
extern s32 func_8012E1E4();
extern void func_800FCEB4();
#endif

void func_80105854(void) {
    switch (D_8015A6F0->state) {
    case 0: {
        u16 v = D_8014D258[func_8012E1E4(D_8016B9C0, D_80159674)];
        D_8015A6F0->u10 = v;
        D_8015A6F0->uC = v;
        D_8015A6F0->state = D_8015A6F0->state + 1;
        break;
    }
    case 1:
        if (D_8015A6F0->u24 == 1 && !(D_801501A8 < D_8015A6F0->f6C[D_80159618->idx]) && D_8015A6F0->u48 == 0x19) {
            D_8015A6F0->uC = D_8015A6F0->u10;
            return;
        }
        func_800FCEB4(0);
        break;
    }
}
