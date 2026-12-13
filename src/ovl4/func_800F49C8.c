#include "common.h"

typedef struct { char p0[0x14]; int f14; } S1;
typedef struct { char p0[0xC]; u16 fC; char pe[0x32]; s16 f40; char p42[0x2A]; f32 f6C[1]; } S2;
typedef struct { char p0[0xEE]; u8 fEE; } S3;
int func_800F1EA4();
int func_800F2428();
int func_800F2B04();
int func_800F4BAC();
int func_800F51E4();
int func_800F5614();
int func_800F5770();
int func_800F5E5C();
int func_800F6154();
int func_800F812C();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
int func_8012E1E4();
#endif
extern s32 D_80097EC0;
extern char D_8014D1A8[];
extern u16 D_8014D258[];
extern f64 D_8014EF50;
extern S3 *D_80159618;
extern char D_80159674[];
extern S2 *D_8015A6F0;
extern S1 *D_8016B8E8;

void func_800F49C8(void) {
    if (func_800F5614() && func_800F5770()) return;
    if ((D_80097EC0 & 0x8000) && func_800F5E5C()) return;
    if (D_8016B8E8->f14 == 0x81) {
        if (D_8014EF50 < D_8015A6F0->f6C[D_8015A6F0->f40]) {
            D_8015A6F0->fC = D_8014D258[func_8012E1E4(D_80159674, D_8014D1A8 + D_8015A6F0->f40 * 12)];
        }
    } else {
        if (func_800F6154()) return;
        if (func_800F4BAC()) return;
        if (func_800F51E4()) return;
        if (func_800F2B04()) return;
        if ((D_80159618->fEE & 4) && func_800F2428()) return;
        if (func_800F812C()) return;
        func_800F1EA4();
    }
}
