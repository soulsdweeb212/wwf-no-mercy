#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;
#endif

typedef struct {
    u8 unk0[0x16];
    u8 unk16[0x20];
} Career;

typedef struct {
    u8 pad0[0x124];
    u8 *unk124;
} Game;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0x28];
    u8 unk28[0x1A];
    u8 unk42[8][0x18];
} Match;

#ifdef TARGET_PC
/* PC: D_80159A9C and D_8015897C are no variables of their own: the entries (+0x14) of screen 19 of D_80158360, and
 * +0x4 of screen 5. The match settings D_800A9478 are port_decls.h's MatchRules, whose +0x124 holds a row's number on
 * the PC (chosenRow), where this file's view keeps the N64's address of the row. */
#define D_80159A9C (D_80158360[19].unk14)
extern u8 *D_80106698[][2];
extern MatchRules D_800A9478;
#define D_8015897C (D_80158360[5].unk4)
#else
extern Part *D_80159A9C;
extern u8 *D_80106698[][2];
extern Game D_800A9478;
extern s16 D_8015897C;
#endif
extern S800AA050 D_800AA050;
extern Career D_80158170[];
extern u8 D_80105E18[];
#ifdef TARGET_PC
/* PC: D_80105E3A is no variable of its own: it is the second of the two names of 0x22 bytes at D_80105E18
 * (func_8014130C_ovl3's Names). */
#define D_80105E3A (D_80105E18 + 0x22)
#else
extern u8 D_80105E3A[];
#endif
extern Match D_800A8788;
extern s32 D_8015820C;

u8 *func_8000BBF0(int);
#ifdef TARGET_PC
/* PC: the 0x38-byte rows that MatchRules.chosenRow stands for (port_decls.h): the stables D_800A9990 and overlay 3's
 * rows D_8015B828, whose name both keep at +0x26. */
extern Stable D_800A9990[12];
extern Stable D_8015B828[];

static u8 *chosen_row_name(s32 chosenRow) {
    Stable *row;

    if (chosenRow >= MATCH_ROW_OVL3) {
        row = &D_8015B828[chosenRow - MATCH_ROW_OVL3];
    } else {
        row = &D_800A9990[chosenRow - MATCH_ROW_MAIN];
    }
    return (u8 *)row->name;
}
#endif

/* the text that a text entry screen edits */
u8 *func_8013DC74_ovl3(s32 arg0) {
    u8 *text = NULL;

    switch (arg0) {
    case 0x510A:
        text = D_80106698[D_80159A9C[3].unk74][D_80159A9C[3].unk76];
        break;
    case 0x510B:
#ifdef TARGET_PC
        /* PC: the chosen row's name, by its number (above). */
        text = chosen_row_name(D_800A9478.chosenRow);
#else
        text = D_800A9478.unk124 + 0x26;
#endif
        break;
    case 0x510C:
        text = func_8000BBF0(D_8015897C);
        break;
    case 0x510F:
        text = D_80158170[D_800AA050.unk38].unk16;
        break;
    case 0x5102:
    case 0x5111:
    case 0x5112:
    case 0x5113:
    case 0x5116:
        text = D_80105E18;
        break;
    case 0x5103:
    case 0x5117:
        text = D_80105E3A;
        break;
    case 0x5118:
        text = D_800A8788.unk28;
        break;
    case 0x5119:
        text = D_800A8788.unk42[D_8015820C];
        break;
    case 0x510D:
        text = D_80158170[D_800AA050.unk38].unk0;
        break;
    }
    return text;
}
