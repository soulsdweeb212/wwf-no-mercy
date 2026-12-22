#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_801581E8_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_801581E8 D_801581E8_ovl3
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
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} Save;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Rumble;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

extern Game D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern Stable D_800A9990[];
#ifdef TARGET_PC
/* PC: the s32 at +0x18 of D_800BD930 (main's message queue, 0x18 bytes) is D_800BD948, a variable of its own. */
extern s32 D_800BD948;
#else
extern Rumble D_800BD930;
#endif
extern Career D_800AA050;
extern Save D_800A945C;
extern s16 D_800457A4;
extern s32 D_800457AC;
extern s32 D_8015B80C;
extern s32 D_80097EC0;
extern s8 D_801581E8;

void func_80108550_ovl3(void);
s32 func_801371EC_ovl3(s32);
void func_8010B5A8_ovl3(void);
s32 func_8012D5A4_ovl3(void);
s32 func_8010BE34_ovl3(Menu *, s32);
void func_8000A4DC(s32);

void func_8012D2EC_ovl3(s32 arg0) {
    Menu *m;
    Part *p;
    s32 i;
    s32 n;
    s32 flag;

    func_80108550_ovl3();
    D_800A9478.unk10C = 0;
    D_800A9478.unk10E = 0;
    while (func_801371EC_ovl3(D_800A9478.unk10E) == 0) {
        D_800A9478.unk10E++;
    }
    D_800A9478.unk116 = 0;
    D_800A9478.unk118 = 0;
    D_800A9478.unk104 = 0;
#ifdef TARGET_PC
    /* PC: D_800BD948 (see above). */
    D_800BD948 = 0;
#else
    D_800BD930.unk18 = 0;
#endif
    D_800457AC = 0;
#ifdef TARGET_PC
    /* PC: the chosen row is kept as a number: row n of D_800A9990 is MATCH_ROW_MAIN + n (port_decls.h). */
    D_800A9478.unk124 = MATCH_ROW_MAIN + D_800A9478.unk10E;
#else
    D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
#endif
    func_8010B5A8_ovl3();
    m = &D_80158360[arg0];
    p = m->unk14;
    D_80158360[26].unk14[9].unk62 = 0;
    D_8015B80C = 0;
    D_80097EC0 = 0;
    D_800AA050.unk34 = -1;
    D_80158360[26].unk4 = 0;
    D_80158360[27].unk14[9].unk62 = 0;
    D_80158360[27].unk4 = 0;
    if (D_800457A4 == 0 || D_800457A4 == 2 || D_800457A4 == 3 || D_800457A4 == 4) {
        flag = 0;
    } else {
        flag = 1;
    }
    n = 0;
    switch (arg0) {
    case 2:
        n = 7;
        if (flag) {
            D_800A945C.unk5 = 0;
        }
        break;
    case 3:
        n = 2;
        if (flag) {
            D_800A945C.unk5 = 1;
        }
        break;
    case 4:
        n = 2;
        if (flag) {
            D_800A945C.unk5 = 2;
        }
        break;
    }
    for (i = 0; i < n; i++, p++) {
        flag = 0;
        if (arg0 == 3 && (i == 0 && func_8012D5A4_ovl3() != 0)) {
            flag = 1;
            p->unk4A |= 8;
        }
        if (flag == 0) {
            p->unk4A &= 0xFFF0;
        }
    }
    D_80158360[arg0].unk4 = m->unk4;
    if (m->unk14[m->unk4].unk4A & 0xF) {
        m->unk4 = func_8010BE34_ovl3(m, 0x400);
    }
    D_800A945C.unk4 = arg0;
    D_800A9478.unk100 = 0;
    D_801581E8 = 0;
    func_8000A4DC(0);
}
