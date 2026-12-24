#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
/* PC: D_80159338 is no variable of its own: it is screen 13 of D_80158360. */
#define D_80159338 (D_80158360[13])
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0xE];
    u16 unk5A;
    u8 pad5C[4];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    void *unk68;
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
    s32 unk10;
    Part *unk14;
} Menu;

extern Menu D_80159338;
#endif
extern void *D_80106618;
extern void *D_80106148;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void func_8000093C(void *);
void func_8013C98C_ovl3(s32, s32);

/* func_8013CAE4_ovl3 - name: copyOrSwapWrestlers(a, b, how)
 *
 * Takes the two edit buffers from the heap (D_80106618, 0x138 bytes; D_80106148, 0xD8), turns the slot numbers a and
 * b into wrestler codes (below 0x12: 0xA01 + n, else 0xB01 + (n & 0xF)) and copies b's data over a's
 * (func_8013C98C_ovl3), or swaps them when how is 0x634. Marks in the menu D_80159338 (+0x0A, 0x20 or 0x40) which
 * groups changed, and frees the buffers.
 *
 * Terms:
 *   menu  one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *         cursor is on, +0x14 the address of its entries.
 */
void func_8013CAE4_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    Menu *m = &D_80159338;
    s32 a;
    s32 b;

    D_80106618 = func_800007D4(0x138);
    D_80106148 = func_800007D4(0xD8);
    if (arg0 < 0x12) {
        a = arg0 + 0xA01;
    } else {
        a = (arg0 & 0xF) + 0xB01;
    }
    if (arg1 < 0x12) {
        b = arg1 + 0xA01;
    } else {
        b = (arg1 & 0xF) + 0xB01;
    }
    if (arg2 == 0x634) {
        func_8013C98C_ovl3(a, -1);
        func_8013C98C_ovl3(b, a);
        func_8013C98C_ovl3(-1, b);
        m->unkA |= (arg0 >= 0x12) ? 0x20 : 0x40;
    } else {
        func_8013C98C_ovl3(a, b);
    }
    m->unkA |= (arg1 >= 0x12) ? 0x20 : 0x40;
    func_8000093C(D_80106618);
    D_80106618 = NULL;
    func_8000093C(D_80106148);
    D_80106148 = NULL;
}
