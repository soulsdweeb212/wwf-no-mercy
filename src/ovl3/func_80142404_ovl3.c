#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x15];
    u8 unk61;
    u16 unk62;
    u8 pad64[0x24];
} Part;

void func_80141D0C_ovl3(s32, s32);
void func_80141D50_ovl3(s32, s32, u8 *);
extern Part *D_8015ABAC;
extern s8 D_80105A00[];
extern u8 D_801064E0[];

void func_80142404_ovl3(s32 arg0, s32 arg1) {
    Part *p = D_8015ABAC;
    Part *from = NULL;
    Part *to = NULL;
    s32 i;

    for (i = 0; i < 9; i++, p++) {
        if (p->unk4A & 0xF) {
            break;
        }
        if (p->unk61 == arg0) {
            to = p;
        }
        if (p->unk61 == arg1) {
            from = p;
        }
    }
    if (to != NULL && from != NULL) {
        to->unk62 = from->unk62;
        D_80105A00[arg0] = D_80105A00[arg1];
        D_801064E0[arg0 * 2] = D_801064E0[arg1 * 2];
        D_801064E0[arg0 * 2 + 1] = D_801064E0[arg1 * 2 + 1];
        func_80141D0C_ovl3(arg0, D_80105A00[arg0]);
        func_80141D50_ovl3(arg0, 3, &D_801064E0[arg0 * 2]);
    }
}
