#include "common.h"

typedef struct Man {
    char pad0[0x94];
    u16 unk94;
    char pad96[0x53];
    u8 unkE9;
    char padEA[0x26E];
} Man;                                  /* 0x358 */
/* what one man did in the matches: counts for the player and for the computer (unkE9 & 8) */
typedef struct Rec {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s32 unk18;
} Rec;                                  /* 0x1C */

extern Man D_80159990[];
extern Rec D_800A3DC0[];
extern s32 D_80097EC0;

void func_80119328(s32 *winners, s32 *losers, s32 flags) {
    s32 j;
    s32 n;

    for (n = 0; losers[n] != -1; n++) {
    }
    if (D_80097EC0 & 0x4000) {
        for (; *winners != -1; winners++) {
            if (!(D_80159990[*winners].unk94 & 1)) {
                if (D_80159990[*winners].unkE9 & 8) {
                    D_800A3DC0[*winners].unk2++;
                } else {
                    D_800A3DC0[*winners].unk16++;
                }
            }
            if (flags & 0x4000) {
                if (D_80159990[*winners].unkE9 & 8) {
                    D_800A3DC0[*winners].unk10 += n;
                } else {
                    D_800A3DC0[*winners].unkC += n;
                }
            } else if (flags & 0x2000) {
                if (D_80159990[*winners].unkE9 & 8) {
                    D_800A3DC0[*winners].unk11 += n;
                } else {
                    D_800A3DC0[*winners].unkD += n;
                }
            } else if (flags & 0x10000) {
                if (D_80159990[*winners].unkE9 & 8) {
                    D_800A3DC0[*winners].unk12 += n;
                } else {
                    D_800A3DC0[*winners].unkE += n;
                }
            } else if (flags & 0x80000) {
                if (D_80159990[*winners].unkE9 & 8) {
                    D_800A3DC0[*winners].unk13 += n;
                    if (D_80159990[*winners].unk94 & 1) {
                        D_800A3DC0[*winners].unk15 += n;
                    }
                } else {
                    D_800A3DC0[*winners].unkF += n;
                    if (D_80159990[*winners].unk94 & 1) {
                        D_800A3DC0[*winners].unk14 += n;
                    }
                }
            }
            if (!(D_80159990[*winners].unk94 & 1)) {
                if (D_80159990[*winners].unkE9 & 8) {
                    for (j = 0; losers[j] != -1; j++) {
                        switch (losers[j]) {
                        case 0:
                            D_800A3DC0[*winners].unk8++;
                            break;
                        case 1:
                            D_800A3DC0[*winners].unk9++;
                            break;
                        case 2:
                            D_800A3DC0[*winners].unkA++;
                            break;
                        case 3:
                            D_800A3DC0[*winners].unkB++;
                            break;
                        }
                    }
                } else {
                    for (j = 0; losers[j] != -1; j++) {
                        switch (losers[j]) {
                        case 0:
                            D_800A3DC0[*winners].unk4++;
                            break;
                        case 1:
                            D_800A3DC0[*winners].unk5++;
                            break;
                        case 2:
                            D_800A3DC0[*winners].unk6++;
                            break;
                        case 3:
                            D_800A3DC0[*winners].unk7++;
                            break;
                        }
                    }
                }
            }
        }
        for (; *losers != -1; losers++) {
            if (D_80159990[*losers].unkE9 & 8) {
                D_800A3DC0[*losers].unk3++;
            } else {
                D_800A3DC0[*losers].unk17++;
            }
        }
    }
}
