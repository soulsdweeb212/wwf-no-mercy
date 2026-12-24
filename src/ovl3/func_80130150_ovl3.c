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
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[6];
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
} Unk800A10E4;

extern Unk800A10E4 D_800A10E4;
#ifdef TARGET_PC
/* PC: D_80158FA4 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158FA4 (D_80158360[10].unk14)
#else
extern Part *D_80158FA4;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

/* func_80130150_ovl3 - name: layOutMatchSides(keepX)
 *
 * Lays out the menu at D_80158FA4: entry 0 as a heading (text 0x1200) at x = match settings +0x11A (set to 0x168
 * unless keepX), then two columns of up to 8 entries, D_800A10E4 +0x18 and +0x1C of them (inferred: the two sides),
 * texts 0x1300 + n (+0x80 for the second column), the rest hidden. Resets +0x116 to 0 and +0x118 to -1.
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 */
void func_80130150_ovl3(s32 arg0) {
    Part *p = D_80158FA4;
    s32 count[2];
    s32 flags;
    s32 i;
    s32 j;
    s32 n;
    s32 x;

    if (arg0 == 0) {
        D_800A9478.unk11A = 0x168;
    }
    D_800A9478.unk11C = 0;
    p->unk60 = 0x1200;
    p->unk40 = D_800A9478.unk11A;
    p->unk44 = 24.0f;
    p->unk4C = 0;
    p->unk62 = 1;
    p[17].unk4A |= 1;
    p[18].unk4A |= 1;
    p[19].unk4A |= 1;
    count[0] = D_800A10E4.unk18;
    count[1] = D_800A10E4.unk1C;
    flags = D_800A9478.unk104 & 2;
    if (func_801091F0_ovl3() == 0xF) {
        flags |= 1;
    }
    p = &D_80158FA4[1];
    for (i = 0, n = 0; i < 2; i++) {
        x = (8 - count[i]) * 8;
        for (j = 0; j < count[i]; j++, p++) {
            p->unk60 = n + 0x1300 + (i << 7);
            p->unk4A &= 0xFFF0;
            p->unk40 = D_800A9478.unk11A + p->unk64->unk0;
            p->unk44 = (j - 2) * 16 + x;
            p->unk4C = flags;
            if (!(flags & 1)) {
                p->unk60 |= 0x60;
            }
            n++;
        }
        for (; j < 8; j++, p++) {
            p->unk4A |= 1;
            p->unk60 = 0;
        }
    }
    D_800A9478.unk116 = 0;
    D_800A9478.unk118 = -1;
}
