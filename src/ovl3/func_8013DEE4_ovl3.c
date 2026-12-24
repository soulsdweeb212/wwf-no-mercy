#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries, the entries' definitions and their looks (the rows of D_8014BA98) are
 * port_decls.h's MenuScreen, MenuEntry, MenuEntryDef and MenuEntryStyle, whose fields have the names of this file's
 * views. */
typedef MenuEntryStyle Item;
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0xC];
} Item;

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
    s16 unk52;
    s16 unk54;
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    Item *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    u8 pad7E[0xA];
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
    s32 col;
    s32 row;
    s32 id;
    s32 pos;
} Cur;

typedef struct {
    s32 year;
    s32 month;
    s32 day;
#ifdef TARGET_PC
    /* PC: +0xC, D_8015B824: 0x8015B818 to 0x8015B827 is one object of four s32 (func_801324E8_ovl3 keeps a pair at
     * +0x8), whose last is no variable of its own. */
    s32 unkC;
#endif
} Date;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

void bzero(void *, s32);
u8 *func_8013DC74_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DDD4_ovl3 (it returns a u8) */
s32 func_8013DDD4_ovl3(s32);
#endif
void func_800DD994_ovl1(u8 *, s32, s32);
void func_800DDB74_ovl1(u8 *, s32, s32);
void func_8013E51C_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 */
void func_80007F94(u8 *, u8 *);
#endif
void func_8013DDF0_ovl3(Part *);
#ifdef TARGET_PC
/* PC: D_8015A7F0 is no variable of its own: it is screen 30 of D_80158360; port_decls.h declares D_8014BA98. */
#define D_8015A7F0 (D_80158360[30])
#else
extern Menu D_8015A7F0;
extern Item D_8014BA98[];
#endif
extern S800AA050 D_800AA050;
extern Cur D_801582A0;
extern Date D_8015B818;
#ifdef TARGET_PC
/* PC: D_8015B824 is Date's unkC (above). */
#define D_8015B824 (&D_8015B818.unkC)
#else
extern s32 D_8015B824[];
#endif
extern u8 D_80105538[2][0x22];
#ifdef TARGET_PC
/* PC: D_8010555A is no variable of its own: it is the first byte of the second buffer, D_80105538[1]. */
#define D_8010555A D_80105538[1][0]
#else
extern u8 D_8010555A;
#endif
extern s8 D_800A5710;
extern s32 D_80158208;
extern s32 D_8015820C;
extern s16 D_8015B9E8;

/* func_8013DEE4_ovl3 - name: openTextEntry(textId)
 *
 * Opens the text entry screen (the menu D_8015A7F0) for the text textId: finds the text (func_8013DC74_ovl3; returns
 * 0 when there is none), keeps the id in D_801582A0, reads the text's flags (func_8013DDD4_ovl3: 0x80 no title, 0x40 a
 * title from D_800AA050 +0x34, 0x20 none) and copies the text twice into D_80105538 (the old and the edited one).
 *
 * Terms:
 *   menu  one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *         cursor is on, +0x14 the address of its entries.
 *
 * Worth knowing:
 *   - D_8010555A is the second copy (D_80105538 + 0x22) under a name of its own.
 */
s32 func_8013DEE4_ovl3(s32 arg0) {
    Menu *m;
    Part *p;
    Part *q;
    Part *keys;
    u8 *text;
    s32 flags;
    s32 v;
    s32 i;

    text = func_8013DC74_ovl3(arg0);
    if (text == NULL) {
        return 0;
    }
    D_801582A0.id = arg0;
    flags = func_8013DDD4_ovl3(arg0);
    m = &D_8015A7F0;
    p = m->unk14;
    p[7].unk44 = p[7].unk64->unk2;
    if (flags & 0x80) {
        p[6].unk4A |= 1;
    } else {
        p[6].unk4A &= 0xFFF0;
        if (flags & 0x40) {
            p[6].unk60 = D_800AA050.unk34 + 0x78C0;
            p[6].unk68 = &D_8014BA98[0x3D];
            p[6].unk44 = p[6].unk64->unk2 - 8;
            p[7].unk44 = p[7].unk64->unk2 + 8;
        } else if (flags & 0x20) {
            p[6].unk4A |= 1;
        } else {
            p[6].unk60 = (arg0 & 0x7F) | 0x7D80;
            p[6].unk68 = &D_8014BA98[0x3A];
            p[6].unk44 = p[6].unk64->unk2;
        }
    }
    q = m->unk14;
    q[7].unk60 = (arg0 & 0x7F) | 0x7D00;
    switch (arg0) {
    case 0x5114:
        q[7].unk62 = D_800A5710 | 0x8000;
        break;
    case 0x5116:
        q[7].unk62 = D_80158208;
        break;
    case 0x5119:
        q[7].unk62 = D_8015820C;
        break;
    }
    D_801582A0.pos = 0;
    keys = m->unk14;
    if (flags & 1) {
        m->unkA = 1;
        func_800DD994_ovl1(text, D_8015B824[0], 1);
        v = D_8015B824[0];
        D_8015B818.year = v / 512 % 100 + 0x79E;
        D_8015B818.month = v / 32 % 16;
        D_8015B818.day = v % 32;
        keys[8].unk60 = 0x7C40;
        D_801582A0.pos = 0;
        D_801582A0.col = 0;
        func_8013E51C_ovl3();
    } else if (flags & 2) {
        m->unkA = 2;
        func_800DDB74_ovl1(text, D_8015B824[0], 1);
        v = D_8015B824[0];
        D_8015B818.year = v / 8;
        D_8015B818.month = v % 8 * 10;
        keys[8].unk62 = 0;
        keys[8].unk60 = 0x7C48;
    } else {
        m->unkA = 0;
        keys[8].unk60 = 0x7C00;
    }
    D_801582A0.col = 15;
    D_801582A0.row = 5;
    for (i = 0, q = m->unk14; i < 4; i++, q++) {
        q->unk4A |= 1;
    }
    bzero(D_80105538[0], 0x22);
    func_80007F94(D_80105538[0], text);
    bzero(D_80105538[1], 0x22);
    func_80007F94(D_80105538[1], text);
    q = &m->unk14[4];
    D_8015A7F0.unk4 = 4;
    if (arg0 == 0x5114) {
        q->unk60 = 0x680;
        q->unk4A &= 0xFFFB;
    } else {
        q->unk60 = 0x67F;
        if (m->unkA == 0 && D_8010555A == 0) {
            q->unk4A |= 4;
            if (arg0 == 0x5116) {
                D_801582A0.row = 0;
                D_801582A0.col = 0;
                D_8015A7F0.unk4 = 8;
            } else {
                D_8015A7F0.unk4 = 5;
                D_801582A0.row = 5;
            }
        } else {
            q->unk4A &= 0xFFFB;
        }
    }
    q = m->unk14;
    if (arg0 == 0x5116) {
        q[5].unk4A |= 1;
    } else {
        q[5].unk4A &= 0xFFF0;
    }
    if (arg0 == 0x5117) {
        D_8015B9E8 = 0;
    }
    func_8013DDF0_ovl3(&m->unk14[8]);
    return -1;
}
