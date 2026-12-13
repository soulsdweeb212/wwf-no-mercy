#include "common.h"

extern s16 D_80043610;
extern u8 D_80062B68[][4][4];
extern u8 D_80062B88[][4][4];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800018E0 */
void func_800018E0(u8 *, u8 *, u8);
#endif

void func_80001918(u8 a, u8 b, u8 *c) {
    if (b < 4 && a < 2) {
        func_800018E0(&D_80062B68[D_80043610][b][0], &D_80062B88[D_80043610][b][0], c[0]);
        func_800018E0(&D_80062B68[D_80043610][b][1], &D_80062B88[D_80043610][b][1], c[1]);
        func_800018E0(&D_80062B68[D_80043610][b][2], &D_80062B88[D_80043610][b][2], c[2]);
        func_800018E0(&D_80062B68[D_80043610][b][3], &D_80062B88[D_80043610][b][3], c[3]);
    }
}
