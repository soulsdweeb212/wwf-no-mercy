#include "common.h"

typedef struct { s32 unk0; s32 unk4; } Page;
typedef struct {
    s8 pad0[0xE];
    u16 trig;
    s8 pad10[8];
    Page *page;
    s8 pad1C[0x54];
    s32 unk70;
    s8 pad74[0x1E4];
    s32 unk258;
    s32 unk25C;
    s8 pad260[0x264];
    s32 unk4C4;
    s8 pad4C8[0x7FE];
    s8 unkCC6;
} Work;

void func_80108548_ovl5(s16, u32);
void func_80121BD0_ovl5(u8);
void func_80123074_ovl5(s32, u8, s32, s32);
void func_8012499C_ovl5(Work *);
void func_80136C7C_ovl5(s32, s32);
u8 func_801386E0_ovl5(void);
extern u8 D_80150610;
extern s32 D_80150620;
extern s8 D_80150624;
extern s32 D_80150640;
extern s32 *D_80150644;
extern s32 D_80150648;
extern s32 D_8016DA2C;

s32 func_801203C0_ovl5(Work *arg0) {
    s32 r = func_801386E0_ovl5();

    if (r == 1) {
        return 0;
    }
    if (r == 3) {
        D_80150620 = 1;
    }
    if (r == 4) {
        D_80150620 = 0;
    }
    if (D_80150620 == 2) {
        D_80150644 = &arg0->unk70;
        D_80150648 = 0;
        D_80150640 = 3;
        func_8012499C_ovl5(arg0);
        arg0->unkCC6 = 2;
        return 0;
    }
    if (D_80150620 == 1) {
        func_80121BD0_ovl5(0);
        func_80123074_ovl5(arg0->page->unk0, D_80150610, 0, -1);
        D_8016DA2C = 0xF;
        D_80150624 = 1;
        func_80108548_ovl5(0x402, 0x80);
        D_80150620 = 2;
        return 0;
    }
    if (arg0->trig & 0x8000) {
        if (arg0->unk258 & 0x8000) {
            D_80150620 = 1;
        } else {
            func_80136C7C_ovl5(8, 2);
        }
        return 0;
    }
    if (arg0->trig & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_80150644 = 0;
        D_80150640 = 3;
        D_80150648 = arg0->page->unk4;
        return 0;
    }
    return 1;
}
