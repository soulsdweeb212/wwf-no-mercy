#include "common.h"

#ifdef TARGET_PC
/* PC: an entry's +0x64 is its definition, MenuEntryDef; the entries are port_decls.h's MenuEntry (0xA0 bytes on the
 * PC: its addresses from N64 +0x64 on take 8); a screen is MenuScreen (its entries at +0x14 are a pointer, 8 bytes). */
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
    u8 pad4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    u8 pad52[4];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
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
    u8 pad11A[0xE];
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x1C4];
    s32 unk1C4;
} Match;

#ifdef TARGET_PC
/* PC: the rows are port_decls.h's SaveEntry (D_800A84F8). */
typedef SaveEntry Res;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[1];
} Bracket;

extern Match D_800A8788;
#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Bracket D_800A84F0;
#endif
#ifdef TARGET_PC
/* PC: D_8014FD38 is the table of six lists that the N64 code reaches from 0x40 bytes (16 addresses) before it, for the
 * kinds of match 0x10 to 0x15 (tools/port_data.py, MOVED; inferred: the function has no caller). */
#define ORDER_TABLE_FIRST_KIND 0x10 /* the kind of match of D_8014FD38's first list */
extern u8 *D_8014FD38[6];
#else
extern u8 *D_8014FD38[];
#endif

void func_8012F344_ovl3(s32 arg0) {
    u8 *order = D_800A9478.unk390;
#ifdef TARGET_PC
    /* PC: the table starts at the first kind (see above). */
    u8 *tab = D_8014FD38[D_800A8788.unk1C4 - ORDER_TABLE_FIRST_KIND];
#else
    u8 *tab = D_8014FD38[D_800A8788.unk1C4];
#endif
    u8 *p;
    s32 i;
    s32 n;
    s32 k;

    if (D_800A9478.unk112 == 2) {
        if (arg0 == D_800A9478.unk116) {
            D_800A9478.unk380[arg0] = tab[0];
            D_800A9478.unk380[D_800A9478.unk118] = tab[1];
        } else {
            D_800A9478.unk380[D_800A9478.unk118] = tab[0];
            D_800A9478.unk380[D_800A9478.unk116] = tab[1];
        }
        return;
    }
    D_800A9478.unk380[order[arg0]] = tab[0];
    for (i = D_800A9478.unk112 - 2; i >= 0; i--) {
#ifdef TARGET_PC
        /* PC: the rows are D_800A84F8 (see above). */
        if (D_800A84F8[i].unk2 == 1) {
            p = &order[D_800A84F8[i].unk7];
#else
        if (D_800A84F0.unk8[i].unk2 == 1) {
            p = &order[D_800A84F0.unk8[i].unk7];
#endif
        } else {
#ifdef TARGET_PC
            /* PC: as above. */
            p = &order[D_800A84F8[i].unk6];
#else
            p = &order[D_800A84F0.unk8[i].unk6];
#endif
        }
        n = *p;
        k = i + 1;
        D_800A9478.unk380[n] = tab[D_800A9478.unk112 - k];
    }
}
