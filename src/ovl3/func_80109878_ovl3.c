#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[6];
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: the screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, and port_decls.h declares D_80158360. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    u8 pad48[0x1C];
    ItemDef *unk64;
    u8 pad68[0x20];
} Part;

typedef struct {
    Part *unk0;
} PartList;

typedef struct {
    void *unk0;
    u16 unk4;
    u8 pad6[0xE];
    PartList unk14;
    u8 pad18[0x120];
} Menu;

extern Menu D_80158360[];
#endif

#ifdef TARGET_PC
/* PC: the N64 reaches screen 10's entries through a view of its +0x14 as a record (PartList); here
 * MenuScreen's unk14, the entries' address */
void func_80109878_ovl3(void) {
    Part *entries = D_80158360[10].unk14;
    Part *p;
    s32 i;

    p = entries;
    p->unk40 = D_800A9478.unk11A;
    p->unk44 = 24.0f;
    for (i = 1, p = entries + 1; i < 0x13; i++, p++) {
        p->unk40 = D_800A9478.unk11A + p->unk64->unk0;
        if (D_800A9478.unk112 == 9 && i >= 9 && i < 0x11) {
            p->unk40 -= 120.0f;
        }
    }
}
#else
void func_80109878_ovl3(void) {
    PartList *list = &D_80158360[10].unk14;
    Part *p;
    s32 i;

    p = list->unk0;
    p->unk40 = D_800A9478.unk11A;
    p->unk44 = 24.0f;
    for (i = 1, p = list->unk0 + 1; i < 0x13; i++, p++) {
        p->unk40 = D_800A9478.unk11A + p->unk64->unk0;
        if (D_800A9478.unk112 == 9 && i >= 9 && i < 0x11) {
            p->unk40 -= 120.0f;
        }
    }
}
#endif
