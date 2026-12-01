#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[2];
    s8 unk4F;
    s16 unk50;
} Part;

void func_8012DCA0_ovl3(Part *arg0, Part *arg1, s32 arg2) {
    switch (arg2) {
    case 1:
        if (arg0->unk4C) {
            arg0->unk4C = 1;
            arg1->unk4C = 0;
        } else {
            arg1->unk4C = 1;
        }
        break;
    case 2:
        arg0->unk4C = 1;
        arg1->unk4C = 1;
        break;
    case 3:
        arg0->unk4C = 2;
        arg1->unk4C = 1;
        break;
    }
    arg0->unk50 = arg0->unk4C << 7;
    arg1->unk50 = arg1->unk4C << 7;
}
