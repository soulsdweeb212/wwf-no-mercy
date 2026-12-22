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

void func_80109324_ovl3(s32);
extern s32 D_80147F20;

void func_801094B8_ovl3(void) {
    if (D_800A9478.unk11A != 0) {
        if (D_800A9478.unk11A < 0) {
            D_800A9478.unk11E += 6;
            D_800A9478.unk11A += D_800A9478.unk11E;
            if (D_800A9478.unk11A >= 0) {
                D_800A9478.unk11A = 0;
                D_800A9478.unk11E = 0;
            }
        } else {
            D_800A9478.unk11E -= 6;
            D_800A9478.unk11A += D_800A9478.unk11E;
            if (D_800A9478.unk11A <= 0) {
                D_800A9478.unk11A = 0;
                D_800A9478.unk11E = 0;
            }
        }
    }
    if (D_800A9478.unk11E != 0) {
        D_80158360[0x1A].unkA = 1;
        D_80158360[0x1B].unkA = 1;
    } else {
        D_80158360[0x1A].unkA = 0;
        D_80158360[0x1B].unkA = 0;
    }
    func_80109324_ovl3(D_80147F20);
}
