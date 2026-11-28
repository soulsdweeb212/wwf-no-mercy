#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern void *D_8015A6F0;
void func_800FCEB4(s32, ...);
s32 func_800EC698(void *, s32, s32);
s32 func_80130878(void *, s32);
s32 func_8012F848(void *, s32, s32);
s32 func_8012C928(void *, s32, s32, s32);
s32 func_8012F660(void *, s32);
s32 func_800EB6D4(void *, s32);
s32 func_800EB970(void *, void *, s32, s32 *, s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

void func_8010FCDC(void *arg0) {
    switch (F(F(arg0, void *, 0x2C), s32, 0x18)) {
    case 0:
        func_800EC698(F(arg0, void *, 0x2C), F(arg0, s32, 0), 0xD0);
        func_8012F848(F(arg0, void *, 0x2C), func_80130878(F(arg0, void *, 0x2C), 0), 1);
        F(F(arg0, void *, 0x2C), s32, 0x18) = F(F(arg0, void *, 0x2C), s32, 0x18) + 1;
        return;
    case 1:
        func_8012C928(F(arg0, void *, 0x2C), 0x3F800000, 0, 0xFFFFE);
        func_8012F660(arg0, 0);
        return;
    }
}

s32 func_801109D8(void *arg0) {
    s32 sp18;
    void *a;
    if (!(F(arg0, u16, 0x20) & 0x4000)) return 0;
    a = F(arg0, void *, 0x30);
    if (!(F(F(arg0, void *, 0x2C), u16, 0x82) & F(a, u16, 0x82) & 0x3C5)) return 0;
    if (!(F(a, u16, 0x80) & 8)) return 0;
    if (!func_800EB970(F(arg0, void *, 0x2C), F(arg0, void *, 0x30), 0x43020000, &sp18, 0)) return 0;
    sp18 = func_8012E0DC(func_8012E294(sp18, F(F(arg0, void *, 0x2C), s32, 0x10C)));
    if (sp18 >= 0x200) return 0;
    func_800EB6D4(F(arg0, void *, 0x2C), 0x62);
    return 1;
}

void func_80100624(void) {
    switch (F(D_8015A6F0, s32, 4)) {
    case 0:
        if (F(D_8015A6F0, s32, 0x48) == 0xF) {
            F(D_8015A6F0, s16, 0xC) = 0x4000;
            F(D_8015A6F0, s32, 4) = F(D_8015A6F0, s32, 4) + 1;
            return;
        }
        F(D_8015A6F0, s16, 0x86) = 0;
        func_800FCEB4(0);
        return;
    case 1:
        if (F(D_8015A6F0, s32, 0x24) == 9) {
            F(D_8015A6F0, s32, 4) = 2;
            return;
        }
        F(D_8015A6F0, s16, 0x86) = 0;
        func_800FCEB4(0);
        return;
    case 2:
        if (F(D_8015A6F0, s32, 0x24) != 9) {
            func_800FCEB4(F(D_8015A6F0, s16, 0x86));
        }
        return;
    }
}

void func_80100478(void) {
    switch (F(D_8015A6F0, s32, 4)) {
    case 0:
        F(D_8015A6F0, s16, 0xC) = 0x10;
        F(D_8015A6F0, s32, 4) = F(D_8015A6F0, s32, 4) + 1;
        return;
    case 1:
        if (F(D_8015A6F0, s32, 0x24) == 0x36) {
            F(D_8015A6F0, s32, 4) = 2;
            return;
        }
        F(D_8015A6F0, s16, 0x86) = 0;
        func_800FCEB4(0);
        return;
    case 2:
        if (F(D_8015A6F0, s32, 0x24) != 0x36) {
            func_800FCEB4(F(D_8015A6F0, s16, 0x86));
        }
        return;
    }
}
