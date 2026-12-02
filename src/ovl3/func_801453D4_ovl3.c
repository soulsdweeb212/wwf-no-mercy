#include "common.h"

typedef struct Part {
    char pad0[0x40];
    f32 unk40;
    f32 unk44;
    char pad48[2];
    u16 unk4A;
    char pad4C[0x10];
    u16 unk5C;
    char pad5E[0x16];
    s16 unk74;
    s16 unk76;
    u16 unk78;
    char pad7A[0xE];
} Part;                                 /* 0x88 */

extern Part *D_8015B1C4;

void func_8012D2A0_ovl3(Part *, s32, s32, s32);

void func_801453D4_ovl3(void) {
    Part *part;

    part = D_8015B1C4;
    func_8012D2A0_ovl3(&part[15], 1, 0x30, 0xC0);
    part[15].unk40 = part[15].unk74;
    part[15].unk44 = part[15].unk76;
    if (!(part[13].unk4A & 1)) {
        func_8012D2A0_ovl3(&part[13], 1, 0x30, 0xC0);
        part[13].unk40 = part[13].unk74;
        part[13].unk44 = part[13].unk76;
        part[13].unk5C = part[13].unk78;
    }
    if (!(part[14].unk4A & 1)) {
        func_8012D2A0_ovl3(&part[14], 1, 0x30, 0xC0);
        part[14].unk40 = part[14].unk74;
        part[14].unk44 = part[14].unk76;
        part[14].unk5C = part[14].unk78;
    }
}
