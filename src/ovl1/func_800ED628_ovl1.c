#include "common.h"

typedef struct {
    u8 pad0[0xA];
    u8 unkA;
} S54;

typedef struct {
    u8 pad0[0x2A];
    u16 unk2A;
    u8 pad2C[0x28];
    S54 *unk54;
} S80097EC0;

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4;
} E80102030;

typedef struct {
    u16 unk0[0x68];
    u8 unkD0;
    u8 unkD1;
    u8 unkD2[4];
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
extern s32 D_800A10EC;
extern s32 D_800A4038[];
extern s32 D_800A872C;
extern u8 D_800A9358[];
extern s32 D_800A93C4;
extern s32 D_800AA084;
extern S800BD4D0 D_800BD4D0;
extern s16 D_800BD900[];
extern u16 D_800FBE72[];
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
            D_800BD4D0.unkD2[i] = D_800FBE72[(p->unk0 + i) * 6];
        }
    }
    D_80097EC0.unk2A = p->unk2;
    D_800BD4D0.unkD0 = D_80097EC0.unk54->unkA & 0xF;
    D_800AA084 = -1;
    D_800A10EC = 0;
    D_800A872C = 0x29;
    D_800A93C4 = 0;
    D_800A10D4 = 0;
}
