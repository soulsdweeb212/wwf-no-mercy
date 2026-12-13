#include "common.h"

typedef struct { char p0[4]; s32 state; char p8[4]; u16 h0C; u16 pe; u16 h10; char p12[0x34]; s32 mode; char p4C[0xA]; s16 h56; char p58[0x10]; f32 f68; } S1;
typedef struct { char p0[0x14]; s32 v14; } S2;
extern f64 D_80150118;
extern S2 *D_80159618;
extern char D_80159674[];
extern S1 *D_8015A6F0;
extern S2 *D_8016B8E8;
extern u16 func_800FD934();
extern f32 func_8012E434();
extern int func_8012E578();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4();
#endif

void func_80104BB8(void) {
    char sp10[0x20];
    f32 f;
    switch (D_8015A6F0->state) {
    case 0:
        D_8015A6F0->h10 = func_800FD934();
        D_8015A6F0->state++;
        break;
    case 1:
        if (D_8015A6F0->mode == 0xF) {
            func_8012E578(D_80159618, sp10);
            f = func_8012E434(sp10, D_80159674) + D_80150118;
        } else {
            f = 120.0f;
        }
        if (D_8015A6F0->f68 < f) func_800FCEB4(0);
        if (D_8015A6F0->h56 != D_80159618->v14) func_800FCEB4(0);
        if (D_8016B8E8->v14 != 1) func_800FCEB4(0);
        D_8015A6F0->h0C = D_8015A6F0->h10;
        break;
    }
}
