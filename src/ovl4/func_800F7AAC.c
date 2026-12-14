#include "common.h"

typedef struct { u8 p[0x38]; u32 f; } S2;
typedef struct { u8 p[0x2E4]; SLOT_OF(S2) s; } S3;
typedef struct { u8 p[0x58]; f32 v; } S4;
typedef struct { u8 p0[0x52]; s16 idx; u8 p1[0x82-0x54]; u16 fl; u8 p2[0x8C-0x84]; SLOT_OF(S4) q; } S1;
extern s32 D_800A9950;
extern u8 D_8014D1A8[];
extern f64 D_8014F1C8;
extern S1 *D_80159618;
extern S1 *D_8015A6F0;
extern S3 *D_8016B8E8;
extern u8 D_8016B9C0[];
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
void func_800FCEB4(s32);

s32 func_800F7AAC(void) {
    if ((D_8015A6F0->fl & 1) && !(D_800A9950 & 0x400) && (SLOT_PTR(S2, D_8016B8E8->s)->f & 0x400000) && func_8012E040(0x1F4)) {
        func_800FCEB4(0x43);
        return 1;
    }
    if ((f64)func_8012EA74(D_8016B9C0, D_8014D1A8 + D_8015A6F0->idx * 12) < (f64)SLOT_PTR(S4, D_8015A6F0->q)->v + D_8014F1C8) {
        if ((D_80159618->fl & 1) && (SLOT_PTR(S2, D_8016B8E8->s)->f & 0x100000)) {
            func_800FCEB4(0x42);
            return 1;
        }
        if ((D_80159618->fl & 4) && (SLOT_PTR(S2, D_8016B8E8->s)->f & 0x200000)) {
            func_800FCEB4(0x42);
            return 1;
        }
    }
    return 0;
}
