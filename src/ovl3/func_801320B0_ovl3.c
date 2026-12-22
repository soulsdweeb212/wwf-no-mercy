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
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0xC];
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
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

#ifndef TARGET_PC /* on PC, port_decls.h defines Stable, the rows of D_800A9990 */
typedef struct {
    u8 pad0[0x38];
} Stable;
#endif

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[2];
#ifdef TARGET_PC
    /* PC: port_decls.h's MatchRules.chosenRow: which row, as a number (MATCH_ROW_MAIN, MATCH_ROW_OVL3). */
    s32 unk124;
#else
    Stable *unk124;
#endif
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} Bracket;

extern Game D_800A9478;
extern Bracket D_800A10E4;
#ifdef TARGET_PC
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif
extern s32 D_801581F0[4];
#ifdef TARGET_PC
/* PC: D_8015B818 is one object of four s32; D_8015B820 is its third and fourth numbers. */
extern s32 D_8015B818[4];
#define D_8015B820 (&D_8015B818[2])
#else
extern s32 D_8015B818[2];
extern s32 D_8015B820[2];
#endif
extern s32 D_801582A0[4];

void func_80131ED8_ovl3(s32, s32);
s32 func_801312C4_ovl3(s32);
s32 func_801312CC_ovl3(s32);
s32 func_801318E0_ovl3(s32);

s32 func_801320B0_ovl3(s32 arg0) {
    Menu *m = &D_80158F90;
    Part *parts = m->unk14;
    s32 i;
    s32 r;

    if (D_801582A0[0] != 0) {
        Part *p = &parts[1];

        D_800A9478.unk116 = p[D_8015B818[0]].unk60 & 0xF;
        if (--D_801582A0[0] == 0) {
            func_80131ED8_ovl3(D_801581F0[0], D_8015B818[0]);
            if (m->unk4 == 0x11) {
                if (D_801581F0[0] < 5) {
                    m->unk14[17].unk78 = -1;
                    m->unk14[15].unk4A &= ~4;
                } else {
                    m->unk14[17].unk7A = -1;
                    m->unk14[16].unk4A &= ~4;
                }
            }
            D_801581F0[0] = D_8015B818[0] = -1;
            for (i = 0; i < 3; i++) {
                if (!(m->unk14[20 + i].unk4A & 0xB)) {
                    m->unk14[20 + i].unk4A &= ~4;
                }
            }
        } else {
            p[D_801581F0[0]].unk40 = D_8015B820[0] + (D_801581F0[2] - D_8015B820[0]) * D_801582A0[0] / 12;
            p[D_801581F0[0]].unk44 = D_8015B820[1] + (D_801581F0[3] - D_8015B820[1]) * D_801582A0[0] / 12;
            p[D_8015B818[0]].unk40 = D_801581F0[2] + (D_8015B820[0] - D_801581F0[2]) * D_801582A0[0] / 12;
            p[D_8015B818[0]].unk44 = D_801581F0[3] + (D_8015B820[1] - D_801581F0[3]) * D_801582A0[0] / 12;
        }
        r = 10;
    } else {
        do {
            switch (D_800A10E4.unk14) {
            case 2:
                r = func_801318E0_ovl3(arg0);
                break;
            case 1:
                r = func_801312C4_ovl3(arg0);
                break;
            default:
                r = func_801312CC_ovl3(arg0);
                break;
            }
        } while (m->unk14[m->unk4].unk4A & 0xF);
    }
    return r;
}
