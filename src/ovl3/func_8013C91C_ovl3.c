#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x3C];
} Part;

extern Part *D_8015934C;
extern s16 D_80159342;

s32 func_8013C80C_ovl3(void);
void func_8013C30C_ovl3(s32);

s32 func_8013C91C_ovl3(s32 arg0) {
    Part *p = D_8015934C;
    s32 r = func_8013C80C_ovl3();

    p[6].unk4A |= 1;
    p[7].unk4A |= 1;
    p[9].unk4A |= 1;
    func_8013C30C_ovl3(arg0);
    D_80159342 = arg0;
    return r;
}
