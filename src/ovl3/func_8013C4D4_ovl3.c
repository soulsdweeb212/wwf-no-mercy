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
/* PC: D_80159338 and D_8014BD74 are no variables of their own: screen 13 of D_80158360, and row 61 of D_8014BA98. */
#define D_80159338 (D_80158360[13])
#define D_8014BD74 (&D_8014BA98[61])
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

extern Menu D_80159338;
extern u8 D_8014BD74[];
#endif
extern s32 D_801581F0[4];
extern s32 D_801582A0[4];

s32 func_8013C4D4_ovl3(void) {
    Menu *m = &D_80159338;
    Part *p = m->unk14;
    Part *q;

    m->unkA = 1;
    p += 8;
    p->unk62 = 1;
    p->unk74 = 0;
    p->unk4A |= 1;
    p->unk44 = p->unk64->unk2;
    p->unk68 = D_8014BD74;
    m->unk14[6].unk60 = 0x7A80;
    q = m->unk14;
    q[7].unk60 = 0x7A81;
    q[7].unk62 = 8;
    q[7].unk4A &= 0xFFFB;
    D_801581F0[0] = 1;
    D_801582A0[3] = -1;
    D_801582A0[2] = -1;
    D_801582A0[1] = -1;
    D_801582A0[0] = -1;
    m->unk4 = 0;
    D_801581F0[3] = 0;
    D_801581F0[2] = 0;
    D_801581F0[1] = 0;
    return 0xD;
}
