#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u8 pad62[0x26];
} Part;

extern u16 D_8014FEC0[][3];
extern u16 D_8014FE54[][3];
extern s16 D_80106644;
extern Part *D_80158FA4;
extern Part *D_80159964;
extern Part *D_801595BC;

void func_8012EC60_ovl3(s32 arg0) {
    Part *p;
    u16 *q;
    s32 n;
    s32 i;

    D_80106644 = arg0;
    if (arg0 & 0x80) {
        q = D_8014FEC0[arg0 & 0x7F];
        p = &D_80158FA4[20];
        n = 3;
    } else {
        q = D_8014FE54[arg0 & 0x7F];
        switch (arg0) {
        case 0x10:
        case 0x11:
            p = &D_80159964[8];
            break;
        default:
            p = &D_801595BC[9];
            break;
        }
        n = 3;
    }
    for (i = 0; i < n; p++, i++, q++) {
        if (*q != 0) {
            p->unk4A &= 0xFFF0;
            p->unk60 = *q;
        } else {
            p->unk4A |= 2;
        }
    }
}
