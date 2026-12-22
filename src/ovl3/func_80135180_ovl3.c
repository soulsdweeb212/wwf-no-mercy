#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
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
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

extern S800A9478 D_800A9478;
extern S800A5FB8 D_800A5FB8;
extern s16 D_8015047C[];
extern s32 D_80106450[4];
#ifdef TARGET_PC
/* PC: D_8015A1D8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_8015A1D8 (D_80158360[25])
#else
extern Menu D_8015A1D8;
#endif

void func_80135180_ovl3(s32 arg0) {
    s32 i;
    s32 row;
    Part *p;

    row = -1;
    if (arg0 == 0) {
        if (D_800A9478.unk104 & 1) {
            row = 0;
        } else if (D_800A9478.unk104 & 4) {
            row = 4;
        } else {
            row = (D_800A9478.unk104 & 0x200) ? 0xC : 8;
        }
    }
    p = &D_8015A1D8.unk14[9];
    for (i = 0; i < 4; p++, i++) {
        if (row < 0 || D_8015047C[(row + i) * 2] == -1 || D_800A5FB8.unk70[i] <= 0) {
            p->unk4A |= 1;
            D_80106450[i] = 0;
            p->unk60 = 0x2400;
        } else {
            p->unk4A &= 0xFFF0;
            p->unk40 = D_8015047C[(row + i) * 2];
            p->unk44 = D_8015047C[(row + i) * 2 + 1];
            p->unk60 = D_800A5FB8.unk70[i] + 0x2400;
            D_80106450[i] = 1;
        }
    }
}
