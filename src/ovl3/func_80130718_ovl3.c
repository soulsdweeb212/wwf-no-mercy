#include "common.h"

typedef struct {
    u8 pad0[8];
    u8 unk8[8];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Unk800A9478;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    void *unk34;
} Unk800A10E4;

extern Unk800A84F0 D_800A84F0;
extern Unk800A9478 D_800A9478;
extern Unk800A10E4 D_800A10E4;
extern s32 D_801581F0;
extern s32 D_801581F4;
extern s32 D_801582A0;
extern s32 D_8015B818;
extern s32 D_8015B81C;
extern s16 D_80158F94;
void func_80130150_ovl3(s32);
void func_80130028_ovl3(void);
void func_8012EC60_ovl3(s32);

s32 func_80130718_ovl3(void) {
    s16 n = D_800A9478.unk112;

    D_800A10E4.unk14 = 0;
    if (n < 9) {
        D_800A10E4.unk18 = n;
        D_800A10E4.unk1C = 0;
    } else {
        D_800A10E4.unk1C = n / 2;
        D_800A10E4.unk18 = D_800A10E4.unk1C + (n & 1);
    }
    func_80130150_ovl3(0);
    func_80130028_ovl3();
    D_800A10E4.unk30 = -1;
    D_800A10E4.unk34 = D_800A84F0.unk8;
    D_800A9478.unk116 = D_800A9478.unk118 = -1;
    D_800A10E4.unk28 = 0;
    D_800A10E4.unk24 = 0;
    D_801581F4 = D_8015B81C = -1;
    D_801581F0 = D_8015B818 = -1;
    D_801582A0 = 0;
    D_80158F94 = 0x14;
    func_8012EC60_ovl3(0x83);
    return 0xA;
}
