#include "common.h"

s32 func_800F2968(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
s32 func_800FCEB4(s32);
#endif
s32 func_800FCFA4(void *);
s32 func_8012E040(s32);
extern char D_801456AC, D_801456B8;
extern s16 D_801456C4[];
extern f64 D_8014F150;
extern f64 D_8014F158;
extern s8 D_80159980;
extern u8 *D_8016B8E8;
extern struct { char pad[0x20]; s32 a; char pad2[0x3C]; f32 f; } *D_8015A6F0;

void func_800F7318(void) {
    f64 f;
    s32 s;
    if (D_8016B8E8[0xEE] & 2) {
        func_800FCEB4(0x32);
        return;
    }
    f = D_8015A6F0->f;
    if (D_8014F150 < f) {
        if (func_8012E040(D_8015A6F0->a)) {
            func_800F2968(1);
        } else {
            func_800FCEB4(0x30);
        }
        return;
    }
    s = D_801456C4[D_80159980];
    if (f < D_8014F158) {
        if (func_8012E040(s * 10)) {
            func_800FCFA4(&D_801456AC);
        } else {
            func_800FCFA4(&D_801456B8);
        }
    } else {
        func_800FCEB4(0x30);
    }
}
