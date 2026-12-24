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

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: D_80158BE8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158BE8 (D_80158360[7])
#else
extern Menu D_80158BE8;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

/* func_8012D918_ovl3 - name: setRulesFromMatchKind()
 *
 * Sets the rule flags (match settings +0x104) and the count at +0x10A from the entry the cursor of D_80158BE8 is on:
 * its +0x60, a text id from 0x851C to 0x852F, picks the flags, by the game mode (modes 1, 4, 5 and 6 have tables of
 * their own). Mode 1 and id 0x8521 also set +0x114 to 4.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 */
void func_8012D918_ovl3(void) {
    Part *p = &D_80158BE8.unk14[D_80158BE8.unk4];

    D_800A9478.unk104 = 0;
    switch (func_801091F0_ovl3()) {
    case 1:
        switch (p->unk60) {
        case 0x8522:
            D_800A9478.unk104 = 0x20200;
            break;
        case 0x8524:
            D_800A9478.unk104 = 0x10200;
            break;
        case 0x8523:
            D_800A9478.unk104 = 0x40200;
            break;
        }
        D_800A9478.unk114 = 4;
        D_800A9478.unk10A = 4;
        break;
    case 4:
        D_800A9478.unk104 = 0x80;
        switch (p->unk60) {
        case 0x851C:
            D_800A9478.unk104 = 0x81;
            D_800A9478.unk10A = 3;
            break;
        case 0x851E:
            D_800A9478.unk104 = 0x84;
            D_800A9478.unk10A = 4;
            break;
        case 0x851F:
            D_800A9478.unk104 = 0x88;
            D_800A9478.unk10A = 4;
            break;
        }
        break;
    case 5:
    case 6:
        if (func_801091F0_ovl3() == 5) {
            D_800A9478.unk104 = 0x40;
        } else {
            D_800A9478.unk104 = 0x100;
        }
        switch (p->unk60) {
        case 0x851C:
            D_800A9478.unk104 |= 1;
            D_800A9478.unk10A = 2;
            break;
        case 0x851D:
            D_800A9478.unk104 |= 2;
            D_800A9478.unk10A = 4;
            break;
        case 0x851E:
            D_800A9478.unk104 |= 4;
            D_800A9478.unk10A = 3;
            break;
        case 0x851F:
            D_800A9478.unk104 |= 8;
            D_800A9478.unk10A = 3;
            break;
        }
        break;
    default:
        switch (p->unk60) {
        case 0x851C:
            D_800A9478.unk104 = 0x1;
            D_800A9478.unk10A = 2;
            break;
        case 0x851D:
            D_800A9478.unk104 = 0x2;
            D_800A9478.unk10A = 4;
            break;
        case 0x851E:
            D_800A9478.unk104 = 0x4;
            D_800A9478.unk10A = 3;
            break;
        case 0x851F:
            D_800A9478.unk104 = 0x8;
            D_800A9478.unk10A = 3;
            break;
        case 0x8520:
            D_800A9478.unk104 = 0x10;
            D_800A9478.unk10A = 2;
            break;
        case 0x8521:
            D_800A9478.unk104 = 0x200;
            D_800A9478.unk10A = 4;
            D_800A9478.unk114 = 4;
            break;
        case 0x8525:
            D_800A9478.unk104 = 0x41;
            D_800A9478.unk10A = 2;
            break;
        case 0x8526:
            D_800A9478.unk104 = 0x42;
            D_800A9478.unk10A = 4;
            break;
        case 0x8527:
            D_800A9478.unk104 = 0x44;
            D_800A9478.unk10A = 3;
            break;
        case 0x8528:
            D_800A9478.unk104 = 0x48;
            D_800A9478.unk10A = 3;
            break;
        case 0x8529:
            D_800A9478.unk104 = 0x81;
            D_800A9478.unk10A = 3;
            break;
        case 0x852A:
            D_800A9478.unk104 = 0x84;
            D_800A9478.unk10A = 4;
            break;
        case 0x852B:
            D_800A9478.unk104 = 0x88;
            D_800A9478.unk10A = 4;
            break;
        case 0x852C:
            D_800A9478.unk104 = 0x101;
            D_800A9478.unk10A = 2;
            break;
        case 0x852D:
            D_800A9478.unk104 = 0x102;
            D_800A9478.unk10A = 4;
            break;
        case 0x852E:
            D_800A9478.unk104 = 0x104;
            D_800A9478.unk10A = 3;
            break;
        case 0x852F:
            D_800A9478.unk104 = 0x108;
            D_800A9478.unk10A = 3;
            break;
        }
        break;
    }
}
