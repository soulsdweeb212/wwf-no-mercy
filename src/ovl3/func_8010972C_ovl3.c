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
/* PC: the screens, their definitions and their entries are port_decls.h's MenuScreen, MenuScreenDef, MenuEntry and
 * MenuEntryDef, and port_decls.h declares D_80158360. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreenDef Def;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
    s16 unk10;
    u8 pad12[2];
    u16 unk14;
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
    ItemDef *unk0;
    u8 unk4;
} Def;

typedef struct {
    Def *unk0;
    u16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
    Part *unk14;
    u8 pad18[0x44];
    s32 unk5C;
    u8 pad60[0xD4];
    s32 unk134;
} Menu;

extern Menu D_80158360[];
#endif

extern s16 D_800457A4;
extern s32 D_80147F20;

s32 func_8010972C_ovl3(s32 arg0) {
    s32 n;
    s32 d;

    D_80147F20 = 1;
    n = D_800457A4 == 0x1A ? 0x1B : 0x1A;
    d = arg0 - D_800A9478.unk10E;
    D_800A9478.unk11A = d < 0 ? (d < -6 ? 0x60 : -0x60) : (d < 6 ? -0x60 : 0x60);
    D_80158360[n].unkC = 0;
    D_80158360[D_800457A4].unkC = D_800A9478.unk11A;
    return n;
}
