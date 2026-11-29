#include "common.h"

typedef struct {
    u16 key;
    u16 v[2];
} Unk800F8F70;

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u8 pad62[0x26];
} Elem;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[4];
    s16 unkA;
    u8 padC[8];
    Elem *unk14;
} Unk80159F68;

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} Unk80097EC0;

extern Unk80097EC0 D_80097EC0;
extern Unk800F8F70 D_800F8F70[];
extern Unk80159F68 D_80159F68;
extern s16 D_80159F6C;

void func_800EBB68_ovl1(s32 arg0) {
    Unk800F8F70 *p = D_800F8F70;
    Unk80159F68 *s;
    Elem *e;
    s32 i;

    D_80097EC0.unk16 = arg0;
    s = &D_80159F68;
    e = s->unk14;
    for (; p->key != 0xC; p++) {
        if (p->key == arg0) {
            for (i = 0; i < 2; i++, e++) {
                if (p->v[i] != 0) {
                    e->unk60 = p->v[i];
                    e->unk4A &= 0xFFF0;
                } else {
                    e->unk4A |= 1;
                }
            }
            break;
        }
    }
    s->unk14[2].unk4A |= 1;
    if (arg0 == 2) {
        s->unkA = 1;
    } else {
        if (arg0 == 0) {
            s->unkA = 2;
        } else {
            s->unkA = 0;
        }
    }
    D_80159F6C = 0;
}
