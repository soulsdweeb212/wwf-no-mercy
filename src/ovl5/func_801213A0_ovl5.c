#include "common.h"

typedef struct { s8 id; s8 pad[0x15]; } Ent;
typedef struct { s16 unk0; char name[0x36]; } Name;
typedef struct { s32 unk0; s32 unk4; } Page;
typedef struct {
    s8 pad0[0xE];
    u16 trig;
    s8 pad10[8];
    Page *page;
    s8 pad1C[0x40];
    s32 unk5C;
} Work;

void func_80108548_ovl5(s16, u32);
void func_80113B2C_ovl5(char *, char *, s32, s32, s32);
extern Name D_800A99B4[];
extern s32 D_80150500;
extern Ent D_80150508[];
extern s32 D_80150620;
extern s32 D_80150640;
extern s32 *D_80150644;
extern s32 D_80150648;

s32 func_801213A0_ovl5(Work *arg0) {
    if (D_80150620 == 1) {
        func_80113B2C_ovl5("Stable Name", D_800A99B4[D_80150508[D_80150500].id].name, 1, 0xE, 0xA);
        D_80150644 = &arg0->unk5C;
        D_80150648 = 0;
        D_80150640 = 3;
        return 0;
    }
    if (arg0->trig & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        D_80150620 = 1;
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
