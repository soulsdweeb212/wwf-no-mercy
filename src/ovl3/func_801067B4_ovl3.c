#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the draw nodes, the screens, their entries and their definitions are port_decls.h's MenuDrawNode, MenuScreen,
 * MenuEntry, MenuScreenDef and MenuEntryDef; the rows of D_8014BA98 are MenuEntryStyle. */
typedef MenuDrawNode DrawNode;
typedef MenuEntryDef ItemDef;
typedef MenuScreenDef Def;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct Node {
    struct Node *unk0;
    struct Node *unk4;
    struct Node *unk8;
    void *unkC;
    void *unk10;
    void *unk14;
    u8 unk18;
    u8 pad19[3];
    f32 unk1C[4][4];
    u8 pad5C[0x80];
    s32 unkDC;
} Node;

typedef struct {
    Node node;
    u8 unkE0[0x40];
    s32 unk120;
    s32 unk124;
} DrawNode;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u8 unk6[4];
    u16 unkA;
    u16 unkC;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    u8 unk12[2];
    u8 unk14;
    u8 unk15;
} ItemDef;

typedef struct {
    ItemDef *unk0;
    u8 unk4;
    u8 unk5[3];
} Def;

typedef struct {
    u8 unk0[12];
} Sub;

typedef struct Part {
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
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    Sub *unk68;
    Node *unk6C;
    struct Part *unk70;
    u16 unk74;
    u16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    Def *unk0;
    s16 unk4;
    u8 pad6[6];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    Part *unk14;
    u8 pad18[0x40];
    Node unk58;
} Menu;
#endif

typedef struct {
    u8 pad0[5];
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x24BD];
    s8 unk24BD;
} S800A1974;

typedef struct {
    u8 pad0[4];
    s32 unk4;
} S800BD94C;

extern u8 D_800F38C0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F3930, D_80155624, D_80155628, D_8014DFC8 and D_80158360 */
extern u8 D_800F3930[];
extern Part *D_80155624;
extern DrawNode *D_80155628;
#endif
extern s16 D_8015563C;
extern Sub D_8014BA98[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014DFC8 and D_80158360, as above */
extern Def D_8014DFC8[0x2B];
extern Menu D_80158360[0x2B];
#endif
extern S800A945C D_800A945C;
#ifdef TARGET_PC /* PC: the s8 at D_800A1974 + 0x24BD is the variable D_800A3E31 (D_800A1974 ends at + 0x244C) */
extern s8 D_800A3E31;
#else
extern S800A1974 D_800A1974;
#endif
#ifdef TARGET_PC
/* PC: port_decls.h declares D_800BD94C, an address (8 bytes here), and func_800015B4. The word at +4 of D_800BD94C
 * that this file clears is its own variable, D_800BD950, as func_80108C54_ovl3 names it. */
extern s32 D_800BD950;
#else
extern S800BD94C D_800BD94C;
void func_800015B4(void *, s32, f32, f32, f32);
#endif
void func_8000161C(void *);
void func_80001684(void *, s32);
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void func_8010791C_ovl3(Part *, s32);

/* func_801067B4_ovl3 - name: buildMenuScreens()
 *
 * Sets the menus' records up from their definitions: the 0x60 draw nodes at D_80155628 (each a scene node at (0, 0, 0)
 * drawing overlay 1's list D_800F3930 with the vertices at D_800F38C0, hidden: bit 7 of +0x18), then each of the 0x2B
 * screens of D_80158360 from its definition in D_8014DFC8 (its entry count at +4, its entry definitions at +0): the
 * screen's scene node and matrix, and one entry record for each definition, taken in turn from the block at
 * D_80155624 (D_8015563C counts them). Then clears D_800A945C + 5, D_800A1974 + 0x24BD and D_800BD950.
 *
 * Terms:
 *   draw node   a 0x128-byte record that starts with a scene node; +0x120 says whether it is in use (func_80108664_ovl3
 *               finds a free one).
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - An entry's place (+0x40, +0x44) comes from its definition's first two s16s, its links: +0x68 a row of
 *     D_8014BA98 (by the definition's +0xE), +0x70 another entry of the same screen (by +0x10, -1 for none).
 *   - Screen 0's +0xE and +0x12 are 0, every other screen's 0x88 and 0x10 (inferred: where it slides in from).
 *   - The C names the word cleared last D_800BD94C + 4; func_80108C54_ovl3 names the same word D_800BD950.
 */
void func_801067B4_ovl3(void) {
    s32 i;
    s32 j;
    s32 max;
    DrawNode *n;
    Menu *m;
    Def *it;
    Part *p;
    ItemDef *d;

    for (j = 0, n = D_80155628; j < 0x60; j++, n++) {
        n->unk120 = 0;
        func_800015B4(n, 3, 0.0f, 0.0f, 0.0f);
#ifdef TARGET_PC /* PC: SceneNode names its vertices vtx and its display list dl */
        n->node.vtx = D_800F38C0;
        n->node.dl = D_800F3930;
#else
        n->node.unkC = D_800F38C0;
        n->node.unk10 = D_800F3930;
#endif
        func_80001684(n, 1);
        func_8000161C(n);
        n->node.unk18 |= 0x80;
    }
    max = 0;
    for (i = 0, it = D_8014DFC8, m = D_80158360; i < 0x2B; i++, it++, m++) {
        m->unk0 = it;
        m->unk4 = 0;
        m->unkC = 0;
        m->unk10 = 0;
        if (i == 0) {
            m->unkE = 0;
            m->unk12 = 0;
        } else {
            m->unkE = 0x88;
            m->unk12 = 0x10;
        }
#ifdef TARGET_PC /* PC: +0x134, the word after the node, is MenuScreen's unk134, an address */
        m->unk134 = NULL;
#else
        m->unk58.unkDC = 0;
#endif
        p = &D_80155624[D_8015563C];
        m->unk14 = p;
        d = it->unk0;
        func_800015B4(&m->unk58, 3, 0.0f, 0.0f, 0.0f);
#ifdef TARGET_PC /* PC: the node's local matrix, +0x1C, is SceneNode's local */
        func_80035D50(m->unk58.local, 0.0f, 0.0f, 180.0f, 1.0f, 0.0f, 214.0f, -900.0f);
#else
        func_80035D50(m->unk58.unk1C, 0.0f, 0.0f, 180.0f, 1.0f, 0.0f, 214.0f, -900.0f);
#endif
        for (j = 0; j < it->unk4; j++, p++, d++) {
            p->unk48 = 0;
            p->unk4F = 0;
            p->unk40 = d->unk0;
            p->unk44 = d->unk2;
            p->unk5C = d->unk4;
            if (d->unkF & 0x20) {
                p->unk74 = d->unk0;
                p->unk76 = d->unk2;
            }
            p->unk50 = 0;
            p->unk52 = 0;
            p->unk54 = 0;
            p->unk58 = 0;
            p->unk56 = 0;
            p->unk59 = 0;
            p->unk64 = d;
            p->unk68 = &D_8014BA98[d->unkE];
            func_8010791C_ovl3(p, 0);
            p->unk60 = d->unkA;
            p->unk62 = 0;
#ifdef TARGET_PC
            /* PC: the byte +0x15 that the N64 reads is the low byte of the definition's 16-bit +0x14. */
            p->unk4C = (u8)d->unk14 >> 4;
            p->unk4D = (u8)d->unk14 >> 4;
            p->unk4E = (u8)d->unk14 >> 4;
            p->unk5A = d->unkC;
            p->unk4A = (u8)d->unk14 << 8;
#else
            p->unk4C = d->unk15 >> 4;
            p->unk4D = d->unk15 >> 4;
            p->unk4E = d->unk15 >> 4;
            p->unk5A = d->unkC;
            p->unk4A = d->unk15 << 8;
#endif
            if (d->unk10 != -1) {
                p->unk70 = &m->unk14[d->unk10];
            } else {
                p->unk70 = NULL;
            }
            p->unk6C = NULL;
            D_8015563C++;
        }
        if (max < j) {
            max = j;
        }
    }
    D_800A945C.unk5 = -1;
#ifdef TARGET_PC /* PC: D_800A3E31, as above */
    D_800A3E31 = 0;
#else
    D_800A1974.unk24BD = 0;
#endif
#ifdef TARGET_PC /* PC: the word after D_800BD94C, as above */
    D_800BD950 = 0;
#else
    D_800BD94C.unk4 = 0;
#endif
}
