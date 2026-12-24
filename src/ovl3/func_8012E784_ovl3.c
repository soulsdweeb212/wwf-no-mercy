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
    s8 unk4D;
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
    s8 unk0;
    s8 unk1;
    s8 unk2;
} Rule;

extern Rule *D_8015B928;
#ifdef TARGET_PC
/* PC: D_80158159 is byte 5 of D_80158154 (s8 [6], port_decls.h; a name inside another object). */
#define D_80158159 (&D_80158154[5])
#else
extern s8 D_80158159[];
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

/* func_8012E784_ovl3 - name: setCountEntry(entry, count)
 *
 * Sets up the entry that chooses a number of wrestlers (inferred): with rule flag 0x200 its value is the saved count
 * (D_80158159, else D_8015B928's +2, else count) divided by 4, text 0x840; in game mode 2 it is count, text 0x801;
 * otherwise the saved count less 1 (16 when there is none), which also becomes the match settings' +0x112, text
 * 0x801. Copies the value to +0x4C, +0x4E and +0x62, and +0x50 to 128 times it.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 */
void func_8012E784_ovl3(Part *arg0, s32 arg1) {
    s32 ok;

    if (D_800A9478.unk104 & 0x200) {
        ok = 0;
        if (D_80158159[0] > 0) {
            arg0->unk4D = D_80158159[0] >> 2;
            ok = 1;
        }
        if (ok == 0) {
            if (D_8015B928->unk2 > 0) {
                arg0->unk4D = D_8015B928->unk2 >> 2;
                ok = 1;
            }
            if (ok == 0) {
                arg0->unk4D = arg1 / 4;
            }
        }
        arg0->unk60 = 0x840;
        arg0->unk4A = (arg0->unk4A & 0xFF) | 0x1A00;
    } else if (func_801091F0_ovl3() == 2) {
        arg0->unk4D = arg1;
        arg0->unk60 = 0x801;
        arg0->unk4A = (arg0->unk4A & 0xFF) | 0xE00;
    } else {
        ok = 0;
        if (D_80158159[0] > 0) {
            arg0->unk4D = D_80158159[0] - 1;
            D_800A9478.unk112 = D_80158159[0];
            ok = 1;
        }
        if (ok == 0) {
            if (D_8015B928->unk2 > 0) {
                arg0->unk4D = D_8015B928->unk2 - 1;
                D_800A9478.unk112 = D_8015B928->unk2;
                ok = 1;
            }
            if (ok == 0) {
                D_800A9478.unk112 = 0x10;
                arg0->unk4D = 0xF;
            }
        }
        arg0->unk60 = 0x801;
        arg0->unk4A = (arg0->unk4A & 0xFF) | 0x2F00;
    }
    arg0->unk4E = arg0->unk4D;
    arg0->unk4C = arg0->unk4D;
    arg0->unk62 = arg0->unk4D;
    arg0->unk50 = arg0->unk4E * 128;
}
