#include "common.h"

typedef struct S8009ED0C {
    char pad0[0x10];
    s32 unk10;
} S8009ED0C;
typedef struct S800A84F0 {
    char pad0[0x23C];
    s32 unk23C;
} S800A84F0;

extern s32 D_800457A0;
extern s32 D_80097EC0;
extern S8009ED0C D_8009ED0C;
extern s32 D_800A10B0;
extern S800A84F0 D_800A84F0;
extern s32 D_801056D0;
extern s32 D_80124148;
extern s32 D_8015CD04;
extern s32 D_8015CD80;

void func_8002585C(void);
void func_800E18E4_ovl1(s16 ***);
void func_800E2E88_ovl1(void);
void func_801067B4_ovl2(void);
s32 func_8010CD18_ovl2(void);
void func_801178A0_ovl2(void);
void func_8011D640_ovl2(void);

void func_80106804_ovl2(void) {
    func_800E18E4_ovl1(&D_80124148);
    D_800457A0 = 0;
    D_801056D0 = 0xFF;
    D_8015CD04 = 0;
    func_801067B4_ovl2();
    if (D_800A10B0 != 0x18) {
        func_800E2E88_ovl1();
    }
    if (D_800A10B0 & 0x30) {
        D_8009ED0C.unk10 = 2;
        if (D_800A10B0 == 0x18 && !(D_80097EC0 & 0x08000000)) {
            D_800A84F0.unk23C = func_8010CD18_ovl2();
        }
    } else {
        D_80097EC0 = 0;
        func_801178A0_ovl2();
        D_8015CD80 = 0x20;
    }
    func_8011D640_ovl2();
    func_8002585C();
}
