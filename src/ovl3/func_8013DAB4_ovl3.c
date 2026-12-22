#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0xE];
    u16 unk5A;
    u8 pad5C[4];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    void *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;

extern Menu D_80159470;
extern s32 D_801581C8[];
extern u16 D_80106640;
extern s32 D_8015B9E0;

s32 func_8013D8F0_ovl3(s32);

s32 func_8013DAB4_ovl3(void) {
    Menu *m = &D_80159470;
    s32 top = m->unkA;
    s32 cur = m->unk4;
    Part *p = m->unk14;

    if (D_80106640 & 0x800) {
        cur--;
    } else if (D_80106640 & 8) {
        cur -= 6;
    } else if (D_80106640 & 0x400) {
        cur++;
    } else if (D_80106640 & 4) {
        cur += 6;
    }
    if (cur < 0) {
        top += cur;
        cur = 0;
        if (top < 0) {
            top = 0;
        }
    }
    if (cur >= 6) {
        top += cur - 5;
        cur = 5;
        if (top > D_801581C8[0] - 6) {
            top = D_801581C8[0] - 6;
        }
    }
    if (cur != m->unk4) {
        m->unk4 = cur;
        D_8015B9E0 = 0x404;
    }
    if (top != m->unkA) {
        m->unkA = top;
        func_8013D8F0_ovl3(m->unkA);
        D_8015B9E0 = 0x404;
        p[7].unk60 = m->unkA + 0xC00;
    }
    return -1;
}
