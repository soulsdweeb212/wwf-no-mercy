#include "common.h"

s32 func_800F2968(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
s32 func_800FCEB4(s32);
#endif
s32 func_800FCFA4(void *);
s32 func_8012E040(s32);
extern char D_801456D0, D_801456DC;
extern s16 D_801456E8[];
extern f64 D_8014F160;
extern f64 D_8014F168;
extern s8 D_80159980;
extern u8 *D_8016B8E8;
extern struct { char pad[0x20]; s32 a; char pad2[0x3C]; f32 f; } *D_8015A6F0;

void func_800F7400(void) {
    f64 f;
    s32 a;
    if (D_8016B8E8[0xEE] & 2) {
        a = 0x32;
    } else if (!func_8012E040(D_8015A6F0->a)) {
        a = 0x30;
    } else {
        f = D_8015A6F0->f;
        if (D_8014F160 < f) {
            if (func_8012E040(D_8015A6F0->a)) {
                func_800F2968(1);
                return;
            }
            a = 0x30;
        } else if (!(D_8014F168 < f)) {
            if (func_8012E040(D_801456E8[D_80159980] * 10)) {
                func_800FCFA4(&D_801456D0);
            } else {
                func_800FCFA4(&D_801456DC);
            }
            return;
        } else {
            a = 0x30;
        }
    }
    func_800FCEB4(a);
}
