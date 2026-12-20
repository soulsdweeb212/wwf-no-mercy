#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} Sub;

void func_8010A860_ovl2(void);
s32 func_80109F88_ovl2(s32, s32);
s32 func_8010CF04_ovl2(s32, s32, s32, s32);
void func_8010DC70_ovl2(s32);
#ifndef TARGET_PC /* on PC, D_80091CB5 is four s8 (group A's decision); the others are its entries 1 to 3 */
extern s8 D_80091CB5;
extern s8 D_80091CB6;
extern s8 D_80091CB7;
extern s8 D_80091CB8;
#else
extern s8 D_80091CB5[4];
#define D_80091CB6 D_80091CB5[1]
#define D_80091CB7 D_80091CB5[2]
#define D_80091CB8 D_80091CB5[3]
#endif
typedef struct {
    u8 pad0[0x54];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    Sub *unk54;
#endif
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow), "S80097EC0 follows RunRecord");
#endif

extern S80097EC0 D_80097EC0;
extern s32 D_8009ED1C;
extern s16 D_8009EDD4;
extern s32 D_800A4038[];
extern s32 D_800A872C;
extern s32 D_800A8958[];
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern u8 D_800BD5A0;
extern u8 D_800BD5A2[];
extern u16 D_800BD900[];
extern s32 D_80133C84;
extern s16 D_80133C88;
extern s32 D_8015CD60[];

/* func_8010CFA8_ovl2 - name: startSceneMatch(first, flags)
 *
 * Sets up the match that a step of the scripted screens asks for (startSceneStep, func_8010D29C_ovl2, passes the
 * wrestler number and the action's flags when they have a bit of 0x700): one entrant, or two with flag 0x400 (the
 * rule flags D_800A957C then become 2, else 1), each from the code D_800BD900[first + i] (id in the low 12 bits,
 * costume in bits 12 and 13) into D_800A4038 and D_800A8958. Then resets overlay 2's screen state
 * (resetOpeningState, func_8010A860_ovl2), sets D_8009EDD4 and D_8009ED1C to 1 and D_80133C88 to -1, calls
 * func_8010DC70_ovl2 with D_800BD5A0 + 0x10 (flag 0x100) or D_800BD5A0 + 6, sets the four bytes D_80091CB5 to
 * D_80091CB8 to -1, and gives each entrant its flags D_8015CD60[i]: 0x4000 when bit 2 (0x4) of the current match's
 * +0x10 is set, and more from func_8010CF04_ovl2 when the byte D_800BD5A2[first + i] is not 0. Last it starts screen
 * 6 (flag 0x100) or 5 (startScreen, func_80109F88_ovl2, result kept in D_80133C84) and sets the screen number
 * D_800A872C to 0x2B.
 *
 * Worth knowing:
 *   - The current match is the row of D_800F8FA4 whose address run record +0x54 holds (setCurrentMatch,
 *     func_800ED130_ovl1); the code reads it without a test.
 *   - D_800BD900 is read here as 16-bit codes; the same memory from +0x10 on holds the progress bits.
 */
void func_8010CFA8_ovl2(s32 arg0, s32 arg1) {
    s32 n;
    s32 i;
    s32 v;

    if (arg1 & 0x400) {
        D_800A957C = 2;
        n = 1;
    } else {
        D_800A957C = 1;
        n = 0;
    }
    for (i = 0; i < n + 1; i++) {
        D_800A4038[i] = D_800BD900[arg0 + i] & 0xFFF;
        D_800A8958[i] = (D_800BD900[arg0 + i] >> 12) & 3;
    }
    func_8010A860_ovl2();
    D_8009EDD4 = 1;
    D_8009ED1C = 1;
    D_80133C88 = -1;
    if (arg1 & 0x100) {
        func_8010DC70_ovl2(D_800BD5A0 + 0x10);
        D_80133C84 = 6;
    } else {
        func_8010DC70_ovl2(D_800BD5A0 + 6);
        D_80133C84 = 5;
    }
#ifdef TARGET_PC
    /* PC: D_80091CB5 is the array's first entry. */
    D_80091CB5[0] = D_80091CB6 = D_80091CB7 = D_80091CB8 = -1;
#else
    D_80091CB5 = D_80091CB6 = D_80091CB7 = D_80091CB8 = -1;
#endif
    for (i = 0; i < n + 1; i++) {
        D_8015CD60[i] = 0;
#ifdef TARGET_PC
        /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (port_decls.h, RunRecord). */
        if (D_800F8FA4[D_80097EC0.matchRow].unk10 & 4) {
#else
        if (D_80097EC0.unk54->unk10 & 4) {
#endif
            D_8015CD60[i] = 0x4000;
        }
        v = D_800BD5A2[arg0 + i];
        if (v != 0) {
            D_8015CD60[i] |= func_8010CF04_ovl2(D_800A4038[i], D_800A8958[i], i, v - 1);
        }
    }
    D_80133C84 = func_80109F88_ovl2(D_80133C84, 1);
    D_800A872C = 0x2B;
}
