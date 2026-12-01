#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Unk800A9478;

extern Unk800A9478 D_800A9478;
void func_80135728_ovl3(s32);
void func_80136784_ovl3(s32);
void func_80135534_ovl3(s32);
void func_80130718_ovl3(void);
void func_80130888_ovl3(void);

s32 func_80130ACC_ovl3(void) {
    s32 r;

    if (D_800A9478.unk112 < 3) {
        D_800A9478.unk116 = 0;
        D_800A9478.unk118 = 1;
        func_80135728_ovl3(0);
        func_80136784_ovl3(1);
        func_80135534_ovl3(1);
        r = 0x19;
    } else {
        func_80130718_ovl3();
        func_80130888_ovl3();
        r = 0xA;
    }
    return r;
}
