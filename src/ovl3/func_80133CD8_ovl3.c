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
    u8 pad0[0x32];
    s16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} Unk800A3E48;

#ifdef TARGET_PC
/* PC: D_80159E30 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80159E30 (D_80158360[22])
#else
extern Menu D_80159E30;
#endif
extern Unk800A3E48 D_800A3E48;
void func_800E3664_ovl1(void);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A830 (it returns the address of a text). func_8003D7C0 counts the characters of
 * a text, as its definition says: s8 *. */
s32 func_8003D7C0(s8 *text);
#else
s32 func_8000A830(s32, s32);
s32 func_8003D7C0(s32);
#endif
s16 func_8010BE34_ovl3(Menu *, s32);

/* func_80133CD8_ovl3 - name: markPairPickEntries()
 *
 * Unpacks the pair picks (func_800E3664_ovl1) and marks the 8 entries of the menu D_80159E30: entries 0 to 6 by
 * whether group i is set and has bit 1 clear (flag 8), entry 7 hidden when the text of wrestler 0xC00 is empty.
 * Puts the cursor on entry 0.
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - func_8003D7C0 counts a text's characters (its definition takes s8 *).
 */
#ifdef TARGET_PC
/* PC: the same steps, with the seven groups of D_800A3E48 in a loop of their own and entry 7's test of the text after
 * it: the N64 loop runs to 8 and takes i == 7 apart inside, so the tools would see unk68[7], one group past the
 * object's end. The text's address is a pointer; its characters are bytes, which func_8003D7C0 reads as s8. */
void func_80133CD8_ovl3(void) {
    Menu *m = &D_80159E30;
    Part *p = m->unk14;
    s32 i;
    u8 *text;

    func_800E3664_ovl1();
    for (i = 0; i < 7; p++, i++) {
        if (D_800A3E48.unk68[i].unk32 != 0 && !(D_800A3E48.unk68[i].unk32 & 2)) {
            p->unk4A |= 8;
        } else {
            p->unk4A &= ~8;
        }
    }
    text = func_8000A830(0xC00, 0);
    if (func_8003D7C0((s8 *)text) == 0) {
        p->unk4A |= 1;
    } else {
        p->unk4A &= 0xFFF0;
    }
    D_80159E30.unk4 = 0;
    if (m->unk14[m->unk4].unk4A & 0xF) {
        m->unk4 = func_8010BE34_ovl3(m, 0x100);
    }
}
#else
void func_80133CD8_ovl3(void) {
    Menu *m = &D_80159E30;
    Part *p = m->unk14;
    s32 i;

    func_800E3664_ovl1();
    for (i = 0; i < 8; p++, i++) {
        if (i == 7) {
            if (func_8003D7C0(func_8000A830(0xC00, 0)) == 0) {
                p->unk4A |= 1;
            } else {
                p->unk4A &= 0xFFF0;
            }
        } else {
            if (D_800A3E48.unk68[i].unk32 != 0 && !(D_800A3E48.unk68[i].unk32 & 2)) {
                p->unk4A |= 8;
            } else {
                p->unk4A &= ~8;
            }
        }
    }
    D_80159E30.unk4 = 0;
    if (m->unk14[m->unk4].unk4A & 0xF) {
        m->unk4 = func_8010BE34_ovl3(m, 0x100);
    }
}
#endif
