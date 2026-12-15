#include "common.h"

typedef struct Man {
    char pad0[0x94];
    u16 unk94;
    char pad96[0xA];
    s16 unkA0;
    char padA2[8];
    s16 unkAA;
    char padAC[0x2A];
    s16 unkD6;
    char padD8[0x11];
    u8 unkE9;
    char padEA[7];
    u8 unkF1;
    char padF2;
    u8 unkF3;
    char padF4[4];
    u8 unkF8;
    char padF9[0x25F];
} Man;                                  /* 0x358 */

/* one decision of the match: when, with which move, how */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s32 unk8;
} Fall;
typedef struct { char pad0[0x68]; Fall unk68[1]; } S800A8458;
typedef struct {
    char pad0[5];
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8[4];
    char padC[0x60];
    s32 unk6C[4];
    s32 unk7C;
} S8009FDEC;
typedef struct { char pad0[0x18]; u64 unk18; u64 unk20; } S800AA050;

extern Man D_80159990[];
extern S8009FDEC D_8009FDEC;
#ifdef TARGET_PC
/* PC: D_800A10EC is inside the object at D_800A10E4. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A10E4[];
#define D_800A10EC (*(s32 *)(D_800A10E4 + 0x8))
#else
extern s32 D_800A10EC;                  /* flags of the last decision */
#endif
extern S800A8458 D_800A8458;
#ifdef TARGET_PC
/* PC: D_800A8784 is inside the object at D_800A875C. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A875C[];
#define D_800A8784 (*(s16 *)(D_800A875C + 0x28))
#else
extern s16 D_800A8784;                  /* number of decisions */
#endif
extern S800AA050 D_800AA050;
extern s32 D_80097EC0;
extern s32 D_800A10E0;
extern s32 D_800A9950;
extern u16 D_8014637C[];
extern u16 D_80146384[];
extern s32 D_80146580[];
extern s32 D_80159208;
extern s32 D_80159214;
extern u64 D_80159228[];
extern s32 D_80159628;
extern s32 D_80162A84;
extern s32 D_8016B930[2];

void func_800E12F8(s32);
void func_80119328(s32 *, s32 *, s32);
s32 func_801199F0(s32);
void func_80119C20(void);

/* func_80118A20 - name: recordDecision(winners, losers, flags, count)
 *
 * Writes down a decision of the match. D_800A10EC (the result bits; func_800D9990 calls them D_800A10E4 + 8) gets
 * flags: the kind of decision from func_80116CDC (its reason 8 gives 0x4000, 0x20 gives 0x2000, 0x40 gives 0x10000
 * and so on; 0x400 when it ends the match), then a bit per winner (D_8014637C) and per loser (D_80146384). Only for
 * 0x2000 and 0x4000 does it keep the loser's last move (inferred: pinfall and submission). Seen on the PC: the default
 * match ends with 0x4421. With 0x400 it also keeps the time, the arena and each man's score in D_8009FDEC. */
void func_80118A20(s32 *winners, s32 *losers, s32 flags, s32 count) {
    s32 i;
    s32 wins;
    s32 winTotal;
    s32 losses;
    s32 lossTotal;

    if (count) {
        func_80119328(winners, losers, flags);
    }
    for (i = 0; i < 3; i++) {
        if (losers[i] != -1) {
            D_8009FDEC.unk6C[losers[i]] = D_8016B930[0] * 60 + D_8016B930[1];
        }
    }
    D_800A8784 = 0;
    D_800A8458.unk68[0].unk0 = D_8016B930[0];
    D_800A8458.unk68[0].unk2 = D_8016B930[1];
    if (losers[0] == -1 || !(flags & 0x6000)) {
        D_800A8458.unk68[0].unk4 = -1;
    } else {
        D_800A8458.unk68[0].unk4 = D_80159990[losers[0]].unkD6;
    }
    D_80162A84 = winners[0];
    D_800A10EC = flags;
    if (D_80097EC0 & 0x22000) {
        if (winners[0] != -1 && losers[0] != -1) {
            if (D_80159990[winners[0]].unkE9 & 0x20) {
                D_800A10EC |= 0x100;
            } else {
                D_800A10EC |= 0x200;
            }
        }
    }
    wins = 0;
    winTotal = 0;
    D_80159990[0].unk94 &= ~4;
    D_80159990[1].unk94 &= ~4;
    D_80159990[2].unk94 &= ~4;
    D_80159990[3].unk94 &= ~4;
    for (i = 0; i < 3; i++) {
        if (*winners != -1) {
            D_800A10EC |= D_8014637C[*winners];
            D_80159990[*winners].unk94 |= 4;
            winTotal += D_80159990[*winners].unkAA;
            wins++;
            winners++;
        }
    }
    if (wins != 0) {
        winTotal /= wins;
    }
    losses = 0;
    lossTotal = 0;
    for (i = 0; i < 3; i++) {
        if (*losers != -1) {
            D_800A10EC |= D_80146384[*losers];
            D_80159990[*losers].unk94 |= 1;
            if ((D_80097EC0 & 0x4000) && (D_80097EC0 & 0x200000)) {
                D_80159990[*losers].unkE9 |= 8;
            }
            if ((D_80097EC0 & 0x4000) && (D_800A9950 & 0x100000) && (D_80159990[0].unk94 & 4)) {
                if (D_80159990[*losers].unkF8 <= 0x40) {
                    D_80159228[0] |= 1LL << (0x40 - D_80159990[*losers].unkF8);
                } else {
                    D_80159228[1] |= 1LL << (0x80 - D_80159990[*losers].unkF8);
                }
            }
            if (func_801199F0(*losers)) {
                D_80159990[*losers].unkF1 |= 1;
            } else {
                D_80159990[*losers].unkE9 &= ~0x10;
            }
            lossTotal += D_80159990[*losers].unkAA;
            losses++;
            losers++;
        }
    }
    if (losses != 0) {
        lossTotal /= losses;
    }
    D_800A8458.unk68[D_800A8784].unk8 = D_800A10EC;
    func_80119C20();
    D_80159208 = winTotal - lossTotal;
    if (D_80159208 < 0) {
        D_80159208 = 0;
    }
    D_80159208 *= 100.0 / 255;
    if (D_80097EC0 & 0x1000) {
        if (D_80159990[0].unkF1 & 8) {
            D_8009FDEC.unk7C |= 1;
        }
        if (D_80159990[1].unkF1 & 8) {
            D_8009FDEC.unk7C |= 2;
        }
    }
    if (flags & 0x400) {
        D_800AA050.unk18 = D_80159228[0];
        D_800AA050.unk20 = D_80159228[1];
        D_800A10E0 = D_80159214 - 1;
        D_8009FDEC.unk6 = D_8016B930[0];
        D_8009FDEC.unk7 = D_8016B930[1];
        D_8009FDEC.unk5 = D_80159628;
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1) {
                D_8009FDEC.unk8[i] = D_80159990[i].unkAA;
                if (D_80159990[i].unkF3 & 2) {
                    D_8009FDEC.unk7C |= D_80146580[i];
                }
            }
        }
    }
    D_800A8784++;
    func_800E12F8(D_800A10EC);
}
