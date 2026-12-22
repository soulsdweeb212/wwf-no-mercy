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
    s8 unk0;
    s16 unk2[4];
    u8 unkA[0x14];
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[0x19];
} S800BD4D0;

#ifdef TARGET_PC
/* PC: D_800BD4D0 is 0xD0 bytes; the rows at its +0xD8 are the variable D_800BD5A8 (as the developer boot's table). */
extern Team D_800BD5A8[0x19];
#else
extern S800BD4D0 D_800BD4D0;
#endif
#ifdef TARGET_PC
/* PC: D_80159338 and D_8014BC24 are no variables of their own: screen 13 of D_80158360, and row 33 of D_8014BA98. */
#define D_80159338 (D_80158360[13])
#define D_8014BC24 (&D_8014BA98[33])
#else
extern Menu D_80159338;
extern u8 D_8014BC24[];
#endif

s32 func_8013C88C_ovl3(void) {
    Menu *m = &D_80159338;
    Part *p = m->unk14;
    s32 i;

    p += 8;
    p->unk44 = 0;
    p->unk68 = D_8014BC24;
    p->unk60 = 0x3400;
    p->unk4A &= 0xFFF0;
    for (i = 0; i < 0x19; i++) {
#ifdef TARGET_PC
        /* PC: D_800BD5A8 (see above) */
        if (D_800BD5A8[i].unk2[0] == 0) {
#else
        if (D_800BD4D0.unkD8[i].unk2[0] == 0) {
#endif
            break;
        }
    }
    p->unk62 = i;
    p->unk74 = 0;
    if (i < 5) {
        p->unk76 = 0;
    } else {
        p->unk76 = i - 4;
    }
    D_80159338.unk4 = 4;
    return 0xD;
}
