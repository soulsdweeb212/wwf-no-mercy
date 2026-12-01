#include "common.h"

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;

extern Part *D_8015A804;
extern s32 D_801582A0;
extern s32 D_801582A4;
u8 *func_80113814_ovl3(s32, s32);

u8 *func_8013E47C_ovl3(void) {
    Part *p = &D_8015A804[8];
    u8 *r = func_80113814_ovl3(p->unk60, p->unk62);
    s32 n;

    if (r == NULL) {
        return NULL;
    }
    n = D_801582A0 + (D_801582A4 << 6);
    if (p->unk60 & 0x80) {
        n += 6;
    } else {
        if (D_801582A0 >= 5) {
            n += 2;
        }
        if (D_801582A0 >= 10) {
            n += 2;
        }
    }
    return r + n;
}
