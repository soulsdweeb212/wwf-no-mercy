#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

void *func_800007D4(s32);
extern Entry D_80104D30[];
extern void *D_80105B70;
extern Entry D_80105EA8[];
extern void *D_80106140;

/* Marks every entry of both slot tables free and allocates their two blocks. */
void func_800DF1F0_ovl1(void) {
    Entry *e;
    s32 i;

    for (e = D_80104D30, i = 0; i < 0x80; i++, e++) {
        e->unk0 = -1;
        e->unkC = 0;
        e->unk4 = 0;
    }
    for (e = D_80105EA8, i = 0; i < 0x28; i++, e++) {
        e->unk0 = -1;
        e->unkC = 0;
        e->unk4 = 0;
    }
    D_80106140 = func_800007D4(0x9620);
    D_80105B70 = func_800007D4(0x9360);
}
