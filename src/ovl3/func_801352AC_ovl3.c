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
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    u8 pad52[4];
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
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
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
} Pad;

void func_80135180_ovl3(s32);
extern Pad D_8009EDA0[];
extern u16 D_8010663E[];
extern s32 D_8015B9E0;
extern s32 D_80106450[4];
extern Menu D_8015A1D8;

s32 func_801352AC_ovl3(void) {
    s32 r = -1;
    s32 i;
    s32 n;
    s32 k;
    s32 b;
    Part *p;

    p = &D_8015A1D8.unk14[9];
    for (i = 0, n = 0; i < 4; i++, p++) {
        k = p->unk60 & 0xF;
        if (k != 0) {
            b = D_8009EDA0[k - 1].unk6;
            if (D_80106450[i] != 0) {
                n++;
                if ((b & 0x8000) || (D_8010663E[0] & 0x1000)) {
                    D_80106450[i] = 0;
                    p->unk4A |= 2;
                    D_8015B9E0 = 0x413;
                } else if (b & 0x4000) {
                    r = 0x200;
                }
            } else if (b & 0x4000) {
                D_80106450[i] = 1;
                n += 0x10;
                p->unk4A &= 0xFFFD;
                D_8015B9E0 = 0x403;
            }
        }
    }
    if (n != 0) {
        D_8015A1D8.unk14->unk60 = 0x2101;
        if (n >= 0x10) {
            func_80135180_ovl3(0);
        }
        if (r < 0) {
            return 0x19;
        }
        return r;
    }
    D_8015A1D8.unk14->unk60 = 0x2100;
    return -1;
}
