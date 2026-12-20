#include "common.h"

typedef struct {
    u8 pad0[0xA];
    u8 unkA;
} S54;

typedef struct {
    u8 pad0[0x2A];
    u16 unk2A;
    u8 pad2C[0x28];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    S54 *unk54;
#endif
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow), "S80097EC0 follows RunRecord");
#endif

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4;
} E80102030;

typedef struct {
    u16 unk0[0x68];
#ifndef TARGET_PC /* on PC, the bytes after the 0x68 numbers are the variables D_800BD5A0 and D_800BD5A2 (below) */
    u8 unkD0;
    u8 unkD1;
    u8 unkD2[4];
#endif
} S800BD4D0;

typedef struct {
    u8 unk0[0x114];
} E80097FE0;

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000BAD8 */
void func_8000BAD8(u16, u8, E80097FE0 *);
#endif
void func_800EC554_ovl1(s32, s32);
extern S80097EC0 D_80097EC0;
extern E80097FE0 D_80097FE0[];
extern s32 D_800A10D4;
#ifdef TARGET_PC
/* PC: D_800A10EC is the s32 at +8 of D_800A10E4, the only variable there (docs/port.md, "Names inside other objects").
 */
extern s32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
#else
extern s32 D_800A10EC;
#endif
extern s32 D_800A4038[];
extern s32 D_800A872C;
extern u8 D_800A9358[];
extern s32 D_800A93C4;
#ifdef TARGET_PC
/* PC: D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif
extern S800BD4D0 D_800BD4D0;
#ifdef TARGET_PC
/* PC: the N64 C reaches D_800BD5A0 and D_800BD5A2, which other files name, as D_800BD4D0 + 0xD0 and + 0xD2; on the PC
 * those are variables of their own. */
extern u8 D_800BD5A0;
extern u8 D_800BD5A2[];
#endif
extern s16 D_800BD900[];
#ifndef TARGET_PC /* on PC, the file reads D_800FBE72 as the field +0xA of the rows of D_800FBE68 (port_decls.h) */
extern u16 D_800FBE72[];
#endif
extern E80102030 D_80102030[];

/* func_800ED628_ovl1 - name: setupMatchEntrants(match)
 *
 * Clears the match records (0x6CE4 bytes from D_80097FE0) and the entrant lists, picks the entrants of match match of
 * D_80102030 (pickEntrant), builds each one's record of 0x114 bytes (func_8000BAD8), and sets the states for the
 * match (D_800A872C = 0x29).
 *
 * Worth knowing:
 *   - func_800EEFE0_ovl1 calls it with the run's match number (D_80097EC0 + 0x28, from the match record's +2).
 */
void func_800ED628_ovl1(s32 arg0) {
    E80102030 *p = &D_80102030[arg0];
    s32 i;

    D_800A4038[0] = D_800A4038[1] = D_800A4038[2] = D_800A4038[3] = -1;
    bzero(D_80097FE0, 0x6CE4);
    for (i = 0; i < 101; i++) {
        D_800BD4D0.unk0[i] = 0xFFFF;
    }
    for (i = 0; i < 8; i++) {
        D_800BD900[i] = 0;
    }
    for (i = 0; i < p->unk4; i++) {
        func_800EC554_ovl1(p->unk0 + i, i);
        D_800BD900[i] = (D_800BD4D0.unk0[i & 7] & 0xFFF) | (D_800A9358[i & 7] << 12);
#ifdef TARGET_PC
        /* PC: func_8000BAD8 takes the record of 0x114 bytes as bytes (port_decls.h). */
        func_8000BAD8(D_800BD4D0.unk0[i], D_800A9358[i], D_80097FE0[i].unk0);
#else
        func_8000BAD8(D_800BD4D0.unk0[i], D_800A9358[i], &D_80097FE0[i]);
#endif
        if (i < 4) {
#ifdef TARGET_PC
            /* PC: D_800BD5A2, as above; D_800FBE72[k * 6] is the field +0xA of row k of D_800FBE68. */
            D_800BD5A2[i] = D_800FBE68[p->unk0 + i].unkA;
#else
            D_800BD4D0.unkD2[i] = D_800FBE72[(p->unk0 + i) * 6];
#endif
        }
    }
    D_80097EC0.unk2A = p->unk2;
#ifdef TARGET_PC
    /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (port_decls.h, RunRecord); and
     * D_800BD5A0, as above. */
    D_800BD5A0 = D_800F8FA4[D_80097EC0.matchRow].unkA & 0xF;
#else
    D_800BD4D0.unkD0 = D_80097EC0.unk54->unkA & 0xF;
#endif
    D_800AA084 = -1;
    D_800A10EC = 0;
    D_800A872C = 0x29;
    D_800A93C4 = 0;
    D_800A10D4 = 0;
}
