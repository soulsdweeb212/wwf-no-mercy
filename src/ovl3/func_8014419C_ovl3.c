#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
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
    u8 pad0[0x14];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

void func_8012D2A0_ovl3(Part *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_8015ACD0 and D_8015B1B0 are no variables of their own: screens 34 and 38 of D_80158360. */
#define D_8015ACD0 (D_80158360[34])
#define D_8015B1B0 (D_80158360[38])
#else
extern Menu D_8015ACD0;
extern Menu D_8015B1B0;
#endif

void func_8014419C_ovl3(s32 arg0) {
    Part *p = D_8015ACD0.unk14;

    switch (arg0) {
        case 0:
            p[7].unk4A |= 2;
            func_8012D2A0_ovl3(&p[8], 0, 0x10, 0xE0);
            p[8].unk40 = p[7].unk40;
            p[8].unk62 |= 0x8000;
            p[8].unk44 = p[7].unk44 - 6.0f;
            D_8015B1B0.unk14[16].unk60 = 0x8109;
            break;
        case 1:
            p[7].unk4A &= ~2;
            func_8012D2A0_ovl3(&p[8], 3, 0x50, 0xA0);
            p[8].unk40 = p[7].unk40;
            p[8].unk62 &= 0x7FFF;
            p[8].unk44 = p[7].unk44 - 6.0f;
            break;
        case 2:
            func_8012D2A0_ovl3(&p[7], 0, 0x10, 0xE0);
            p[7].unk40 = p[7].unk40;
            p[7].unk62 |= 0x8000;
            p[7].unk44 = p[7].unk44 - 6.0f;
            D_8015B1B0.unk14[16].unk60 = 0x8109;
            break;
        case 3:
            func_8012D2A0_ovl3(&p[7], 3, 0x50, 0xA0);
            p[7].unk40 = p[7].unk40;
            p[7].unk62 &= 0x7FFF;
            p[7].unk44 = p[7].unk44 - 6.0f;
            break;
    }
}
