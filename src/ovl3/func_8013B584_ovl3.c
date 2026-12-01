#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0xE];
    u16 unk5A;
    u8 pad5C[4];
    u16 unk60;
    u8 pad62[0x26];
} Part;

extern Part *D_801590DC;
extern u16 D_8014FEF8[][2];

void func_8013B584_ovl3(s32 arg0) {
    s32 i;
    u16 (*q)[2];
    Part *p;

    for (i = 0, p = &D_801590DC[8], q = &D_8014FEF8[arg0 * 2]; i < 4; q++, i += 2, p++) {
        if ((*q)[0] != 0) {
            p->unk4A &= 0xFFF0;
            p->unk60 = (*q)[0];
            p->unk5A = (*q)[1];
        } else {
            p->unk4A |= 1;
        }
    }
}
