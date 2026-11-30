#include "common.h"

typedef struct { s32 unk0; s32 unk4; } Page;
typedef struct { s8 b[0x3F]; } Parts;
typedef struct {
    s8 pad0[0x2AF];
    Parts parts;
    s8 pad2EE[2];
    u16 unk2F0;
    s8 pad2F2[0xA];
    s16 unk2FC;
    s8 pad2FE[6];
    u16 unk304;
    s8 pad306[2];
    s32 unk308;
} Sub;
typedef struct {
    s8 pad0[0xE];
    u16 trig;
    s8 pad10[8];
    Page *page;
    s8 pad1C[0x54];
    s32 unk70;
    s8 pad74[0x60];
    s32 unkD4;
    s8 padD8[0x180];
    s32 unk258;
    s32 unk25C;
    s32 unk260;
    s32 unk264;
    s8 pad268[0x254];
    Sub *sub;
    s32 *unk4C0;
    s32 unk4C4;
} Work;

void func_80108548_ovl5(s16, u32);
void func_80121BD0_ovl5(u8);
void func_80123074_ovl5(s32, u8, s32, s32);
extern u8 D_801479A4;
extern u8 D_80150610;
extern s32 D_80150620;
extern s8 D_80150624;
extern s16 D_80150626;
extern s16 D_80150628;
extern u16 D_8015062A;
extern s32 D_80150640;
extern s32 *D_80150644;
extern s32 *D_80150648;
extern s32 *D_8016D9D0;
extern s32 *D_8016D9DC;
extern Parts D_8016D9E8;
extern s32 D_8016DA2C;

s32 func_80120170_ovl5(Work *arg0) {
    if (D_801479A4 != 0) {
        if (arg0->sub->unk2FC == 0) {
            arg0->unk258 = D_80150626;
            arg0->unk25C = D_80150628;
            arg0->sub->unk2F0 = D_8015062A;
            arg0->sub->parts = D_8016D9E8;
            D_801479A4 = 0;
            arg0->unk260 = 0;
            D_80150648 = &arg0->unkD4;
            D_80150640 = 3;
            D_80150644 = 0;
            arg0->sub->unk304 |= 2;
            arg0->unk264 = 1;
        }
        return 0;
    }
    if (arg0->trig & 0x8000) {
        func_80121BD0_ovl5(D_80150620);
        func_80123074_ovl5(arg0->page->unk0, D_80150610, 0, -1);
        D_8016DA2C = 0xF;
        D_80150624 = 1;
        func_80108548_ovl5(0x402, 0x80);
        *D_8016D9D0 = arg0->unk258;
        *D_8016D9DC = arg0->unk25C;
        D_801479A4 = 1;
        return 0;
    }
    if (arg0->trig & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_801479A4 = 1;
        return 0;
    }
    return 1;
}
