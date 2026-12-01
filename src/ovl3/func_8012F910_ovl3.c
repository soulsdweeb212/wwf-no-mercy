#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x64];
    ItemDef *unk64;
    Sub *unk68;
    u8 pad6C[0x1C];
} Part;

extern Part *D_801596F4;
extern Sub D_8014BA98[];

void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8012F47C_ovl3(s32);

void func_8012F910_ovl3(void) {
    Part *p = D_801596F4;
    s32 i;

    for (i = 0; i < 17; i++, p++) {
        func_8012D2A0_ovl3(p, 4, 0x50, 0xA0);
        p->unk68 = &D_8014BA98[p->unk64->unkE];
    }
    func_8012F47C_ovl3(0x80);
}
