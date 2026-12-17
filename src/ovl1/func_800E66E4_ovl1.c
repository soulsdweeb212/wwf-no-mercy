#include "common.h"

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    Item unk0[6];
    u16 unk30;
    u16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

typedef struct {
    u16 unk0;
    u16 unk2;
} E800F6370;

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A830 (it returns the address of a text) and func_8000AE38.
 * func_8003D7C0 counts the characters of a text, as its definition says: s8 *. */
s32 func_8003D7C0(s8 *text);
#else
s32 func_8000A830(s32, s32);
s32 func_8000AE38(s32);
s32 func_8003D7C0(s32);
#endif
void func_800E3664_ovl1(void);
void func_800E665C_ovl1(s32, u16, s32, u16, s32);
extern S800A3E48 D_800A3E48;
extern u16 D_800F6370[];

/* func_800E66E4_ovl1 - name: checkPairPicks(reset)
 *
 * For each of the 7 rows of D_800A3E48 + 0x68: with reset, gives a row whose +2 is 0 the default pair from
 * D_800F6370; without, gives a row the default pair when a wrestler's text (func_8000A830 of row and costume) is
 * empty (row 1 checks both wrestlers).
 *
 * Worth knowing:
 *   - func_8003D7C0 counts a text's characters; an empty text means the pick is not valid (inferred).
 */
void func_800E66E4_ovl1(s32 arg0) {
    Item *p;
    s32 i;
    s32 a;
    s32 b;
    s32 x;
    s32 y;
    s32 bad;

    func_800E3664_ovl1();
    for (i = 0; i < 7; i++) {
        p = D_800A3E48.unk68[i].unk0;
        if (arg0 != 0) {
            if (p->unk2 == 0) {
                func_800E665C_ovl1(i, D_800F6370[i * 2], 0, D_800F6370[i * 2 + 1], 0);
            }
        } else {
            bad = 0;
            a = func_8000AE38(p->unk2);
            b = func_8000AE38(p->unk3);
            x = p->unk4;
            y = p->unk5;
#ifdef TARGET_PC
            /* PC: the text's address is a pointer; its characters are bytes, which func_8003D7C0 reads as s8. */
            if (i == 1) {
                if (func_8003D7C0((s8 *)func_8000A830(a, x)) == 0 || func_8003D7C0((s8 *)func_8000A830(b, y)) == 0) {
                    bad = 1;
                }
            } else if (func_8003D7C0((s8 *)func_8000A830(a, x)) == 0) {
                bad = 1;
            }
#else
            if (i == 1) {
                if (func_8003D7C0(func_8000A830(a, x)) == 0 || func_8003D7C0(func_8000A830(b, y)) == 0) {
                    bad = 1;
                }
            } else if (func_8003D7C0(func_8000A830(a, x)) == 0) {
                bad = 1;
            }
#endif
            if (bad != 0) {
                func_800E665C_ovl1(i, D_800F6370[i * 2], 0, D_800F6370[i * 2 + 1], 0);
            }
        }
    }
}
