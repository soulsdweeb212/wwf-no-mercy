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

extern s8 D_80150008[];
extern s8 D_80150010[];
extern s8 D_80150018[];
extern s8 D_80150020[];
extern s8 D_8015002C[];
extern s8 D_8014FFF8[];
extern s8 D_8014FFF0[];
extern s8 D_80150000[];
extern u8 D_8014FA0C[][6];
extern s32 D_800F2954;
#ifdef TARGET_PC
/* PC: D_80158155 is byte 1 of D_80158154 (s8 [6], port_decls.h; a name inside another object). */
#define D_80158155 (D_80158154[1])
#else
extern s8 D_80158155;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_8012E218_ovl3 */
s32 func_801091F0_ovl3(void);
void func_8012E218_ovl3(s32);
#endif

/* func_8012E0A8_ovl3 - name: pickSlotRow(choice)
 *
 * Takes the same list as openSlotListMenu (func_8012DF98_ovl3) and counts its numbers up to the first negative one,
 * or the first number n whose row in D_8014FA0C starts with a byte not above D_800F2954. D_80158155 becomes choice
 * when choice is 0 or more and not below that count, else the count; then copies row tab[D_80158155] to the match
 * slots (func_8012E218_ovl3).
 */
void func_8012E0A8_ovl3(s32 arg0) {
    s8 *tab;
    s8 *p;
    s32 i;

    if (func_801091F0_ovl3() == 4) {
        if (D_800A9478.unk104 & 1) {
            tab = D_80150008;
        } else if (D_800A9478.unk104 & 4) {
            tab = D_80150010;
        } else {
            tab = D_80150018;
        }
    } else if (D_800A9478.unk104 & 0x200) {
        tab = D_8015002C;
    } else if (D_800A9478.unk104 & 4) {
        tab = D_8014FFF8;
    } else if (D_800A9478.unk104 & 2) {
        tab = D_80150020;
    } else if (D_800A9478.unk104 & 8) {
        tab = D_80150000;
    } else {
        tab = D_8014FFF0;
    }
    for (p = tab, i = 0; i < 8; i++, p++) {
        if (*p < 0) {
            break;
        }
        if (D_8014FA0C[*p][0] <= D_800F2954) {
            break;
        }
    }
    if (arg0 >= 0 && arg0 >= i) {
        D_80158155 = arg0;
    } else {
        D_80158155 = i;
    }
    func_8012E218_ovl3(tab[D_80158155]);
}
