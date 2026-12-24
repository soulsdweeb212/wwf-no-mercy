#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    s16 unk50;
    u8 pad52[0x56 - 0x52];
    u8 unk56;
    u8 pad57[0x5A - 0x57];
    u16 unk5A;
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    u16 unk60;
    u16 unk62;
    void *unk64;
    void *unk68;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0x88 - 0x7C];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA - 6];
    u16 unkA;
    u8 padC[0x14 - 0xC];
    Part *unk14;
    u8 pad18[0x138 - 0x18];
} Menu;
#endif

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x112 - 0x108];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x128 - 0x11A];
    Slot unk128[0x32];
    u8 pad380[0x10];
    u8 unk390[0x10];
} Unk800A9478;

extern Unk800A9478 D_800A9478;
typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
#ifdef TARGET_PC
    /* PC: on the N64 func_80130718_ovl3 leaves the address of D_800A84F0's rows here, which no code reads; the PC
     * keeps no address in D_800A10E4. */
    s32 unk34;
#else
    void *unk34;
#endif
} Unk800A10E4;

extern Unk800A10E4 D_800A10E4;

#ifdef TARGET_PC
/* PC: D_80158FA4, D_80158F94 are places inside the screens D_80158360 (port_decls.h). */
#define D_80158FA4 (D_80158360[10].unk14)
#define D_80158F94 (D_80158360[10].unk4)
#else
extern Part *D_80158FA4;
extern s16 D_80158F94;
#endif
extern s32 D_801581F0[4];
#ifdef TARGET_PC
/* PC: D_8015B820 is the third and fourth numbers of D_8015B818, one object of four s32 (D_8015B824 is the fourth). */
extern s32 D_8015B818[4];
#define D_8015B820 (&D_8015B818[2])
#else
extern s32 D_8015B820[2];
#endif
void func_8010B4A0_ovl3(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_8010791C_ovl3(Part *, s32);

/* func_80131ED8_ovl3 - name: swapSideEntries(a, b)
 *
 * Swaps the wrestlers of entries a + 1 and b + 1 of the menu at D_80158FA4 (func_8010B4A0_ovl3 on their slot
 * numbers, and +0x390 in game mode 15), their +0x4C values and their places, and makes slot a the chosen one.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   menu       one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *              the cursor is on, +0x14 the address of its entries.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 */
void func_80131ED8_ovl3(s32 arg0, s32 arg1) {
    Part *p = &D_80158FA4[arg0 + 1];
    Part *q = &D_80158FA4[arg1 + 1];
    s32 a = p->unk60 & 0xF;
    s32 b = q->unk60 & 0xF;
    s32 t;

    func_8010B4A0_ovl3(a, b);
    if (func_801091F0_ovl3() == 0xF) {
        t = D_800A9478.unk390[a];
        D_800A9478.unk390[a] = D_800A9478.unk390[b];
        D_800A9478.unk390[b] = t;
    }
    D_800A9478.unk116 = a;
    switch (D_800A10E4.unk14) {
    case 2:
        if (D_80158F94 == 0x11) {
            if (a < 5) {
                D_80158FA4[17].unk74 = a;
            } else {
                D_80158FA4[17].unk76 = a - 5;
            }
            break;
        }
        /* fallthrough */
    case 1:
    default:
        D_80158F94 = a + 1;
        break;
    }
    p->unk5C = q->unk5C = 0x400;
    p->unk40 = D_801581F0[2];
    p->unk44 = D_801581F0[3];
    q->unk40 = D_8015B820[0];
    q->unk44 = D_8015B820[1];
    func_8010791C_ovl3(p, 0);
    func_8010791C_ovl3(q, 0);
    p->unk4A &= ~8;
    q->unk4A &= ~8;
    p->unk60 &= ~0x10;
    q->unk60 &= ~0x10;
    t = p->unk4C;
    p->unk4C = q->unk4C;
    q->unk4C = t;
}
