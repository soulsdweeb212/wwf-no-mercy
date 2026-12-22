#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Rect;

extern Rect D_8014E224[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DD9C_ovl3 (a u8, as its definition returns) */
s32 func_8013DD9C_ovl3(s32);
#endif

void func_8011E748_ovl3(u8 arg0, s32 arg1, s32 *arg2) {
    Rect *r = &D_8014E224[arg0];
    s32 n = func_8013DD9C_ovl3(arg1);

    arg2[0] = r->unk0;
    arg2[1] = r->unk2;
    arg2[2] = r->unk4;
    if (n < 20) {
        arg2[3] = (r->unk6 + 6.0) * n * 0.05 - 6.0;
    } else {
        arg2[3] = r->unk6;
    }
}
