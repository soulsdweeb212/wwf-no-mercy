#include "common.h"

typedef struct { s32 unk0; s32 unk4; s32 unk8; u8 padC[0x14]; s16 unk20; u8 pad22[0x22]; u8 unk44[4]; f32 unk48; u8 pad4C[0x10]; s32 unk5C; u8 pad60[0x38]; f32 unk98; f32 unk9C; f32 unkA0; s32 unkA4; u8 padA8[0xC]; } Slot;
extern Slot D_8016AE10[];
extern u8 D_800A9C70[][0x8C];
extern f64 D_80151E68, D_80151E70, D_80151E78, D_80151E80;
s32 func_801409B8();
void func_8012E374(void *, s32 *, s32, void *);
void func_8012EB34(void *, void *, f32 *);
s32 func_8014291C(u8 *a, u8 *b, s32 c) {
    struct { s32 x; s32 y; f32 z; } v;
    f32 sp20[10];
    s32 idx; Slot *s;
    if (c == 0) {
        if (a[0x2F4] != 0 && *(s16 *)(a + 0xA4) == a[0x2F5]) {
            idx = func_801409B8();
            if (idx != -1) {
                s = &D_8016AE10[idx];
                *(s32 *)(a + 0x3C) = idx;
                if (a[0x2F4] == 1) { s->unk0 = 0x20; s->unk20 = 1; }
                else { s->unk0 = 0x1F; s->unk20 = 2; }
                s->unk8 = -1;
                s->unk4 = s->unk0;
                v.x = 0; v.y = 0; v.z = 20.0f;
                func_8012E374(a + 0x144, &v.x, *(s32 *)(a + 0x10C), s->unk44);
                s->unk48 = (*(f32 *)(a + 0x154) + *(f32 *)(b + 0x154)) * D_80151E68;
                func_8012EB34(a + 0x150, b + 0x150, sp20);
                s->unk5C = (s32)sp20[7];
                s->unk98 = sp20[4] * D_80151E70;
                s->unk9C = -(sp20[4] * D_80151E78);
                s->unkA0 = (*(f32 *)(b + 0x154) - *(f32 *)(a + 0x154)) * D_80151E80;
                s->unkA4 = 0;
                D_800A9C70[idx][0] = 0;
                return 1;
            }
        }
    }
    return 0;
}
