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
} ItemDef;

typedef struct {
    u8 pad0[0x44];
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
#endif

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

extern S800AA050 D_800AA050;
#ifdef TARGET_PC
/* PC: D_80159470 is no variable of its own: it is screen 14 of D_80158360. */
#define D_80159470 (D_80158360[14])
#else
extern Menu D_80159470;
#endif
extern s32 D_801581C8[];

s32 func_8013D8F0_ovl3(s32);

void func_8013DA18_ovl3(void) {
    Menu *m = &D_80159470;
    Part *p;

    m->unk14[6].unk60 = D_800AA050.unk34 + 0x7800;
    m->unkA = 0;
    D_801581C8[0] = func_8013D8F0_ovl3(0);
    m->unk4 = 0;
    p = m->unk14;
    if (D_801581C8[0] < 7) {
        p[7].unk4A |= 1;
    } else {
        p[7].unk4A &= 0xFFF0;
        p[7].unk60 = m->unkA + 0xC00;
        p[7].unk62 = (D_801581C8[0] << 8) | 6;
    }
}
