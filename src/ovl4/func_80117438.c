#include "common.h"

typedef struct Man {
    char pad0[8];
    s32 unk8;
    char padC[8];
    s32 unk14;
    char pad18[0x6A];
    u16 unk82;
    char pad84[0x10];
    u16 unk94;
    char pad96[0xA];
    s16 unkA0;
    char padA2[8];
    s16 unkAA;
    char padAC[0x3D];
    u8 unkE9;
    char padEA[7];
    u8 unkF1;
    char padF2[0x266];
} Man;                                  /* 0x358 */
typedef struct {
    char pad0[0xC];
    u16 unkC[4][4];
} S8009FDEC;

extern Man D_80159990[];
extern S8009FDEC D_8009FDEC;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_8014636C[];
extern s32 D_80159218[];

void func_80118A20(s32 *, s32 *, s32, s32);
s32 func_8012E040(s32);

s32 func_80117438(s32 kind, s32 who) {
    s32 a[4];
    s32 b[4];
    s32 none[4];
    s32 score[4];
    s32 nA;
    s32 x;
    s32 hpA;
    s32 scoreA;
    u64 hitsA;
    s32 y;
    s32 hpB;
    s32 nB;
    s32 scoreB;
    u64 hitsB;
    s32 worst;
    s32 max;
    s32 min;
    s32 maxHits;
    s32 best;
    s32 i;
    s32 j;
    s32 lose;
    s32 *p1;
    s32 *p2;

    max = D_80159990[0].unkAA;
    min = D_80159990[1].unkAA;
    nA = 0;
    x = 0;
    hpA = 0;
    scoreA = 0;
    hitsA = 0;
    y = 0;
    hpB = 0;
    nB = 0;
    scoreB = 0;
    hitsB = 0;
    maxHits = 0;
    best = 0;
    worst = 1;
    for (i = 0; i < 4; i++) {
        a[i] = -1;
        b[i] = -1;
        none[i] = -1;
        score[i] = 0;
    }
    if (kind == 0x800000) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && !(D_80159990[i].unkE9 & 4) && (D_80159990[i].unkE9 & 0x10) && !(D_80159990[i].unk94 & 0x200)) {
                break;
            }
        }
        if (i == 4) {
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkA0 != -1) {
                    if (D_80159990[i].unkE9 & 4) {
                        a[0] = i;
                    } else if (D_80159990[i].unkE9 & 0x10) {
                        b[nB++] = i;
                    }
                }
            }
            func_80118A20(a, b, kind | 0x10400, 0);
            return 1;
        }
        if (D_80097EC0 & 0x1000) {
            a[0] = 0;
            b[0] = 1;
            if (D_80159990[0].unk94 & 0x200) {
                func_80118A20(b, a, kind | 0x10400, 0);
            } else {
                func_80118A20(a, b, kind | 0x10400, 0);
            }
        }
        if (D_80097EC0 & 0x28000) {
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unk94 & 0x200)) {
                    a[0] = D_80159990[i].unk8;
                    b[0] = i;
                    func_80118A20(a, b, kind | 0x10400, 0);
                    break;
                }
            }
        }
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unkE9 & 0x10)) {
            if (D_80097EC0 & 0xC000) {
                if (!(D_80159990[i].unk82 & 3)) {
                    if ((D_80159990[i].unkF1 & 1) || D_80159990[i].unk14 == 0xA3) {
                        if (who != 1) {
                            return 0;
                        }
                    } else {
                        b[nB++] = i;
                    }
                } else {
                    a[nA++] = i;
                }
                if (D_80097EC0 & 0x8000) {
                    if (D_800A9950 & 0x80000) {
                        a[i] = i;
                        score[i] = D_80159218[i];
                    } else {
                        if (D_80159990[i].unkAA == max) {
                            if (maxHits < D_8009FDEC.unkC[i][i]) {
                                maxHits = D_8009FDEC.unkC[i][i];
                                best = i;
                            }
                        }
                        if (max < D_80159990[i].unkAA) {
                            max = D_80159990[i].unkAA;
                            best = i;
                        }
                        if (D_80159990[i].unkAA < min) {
                            min = D_80159990[i].unkAA;
                            worst = i;
                        }
                    }
                }
            }
            if (D_80097EC0 & 0x1000) {
                if (a[0] == -1) {
                    a[0] = i;
                    hpA = D_80159990[i].unkAA;
                    hitsA = D_8009FDEC.unkC[i][i];
                    scoreA = D_80159218[i];
                    if (!(D_80159990[i].unk82 & 3)) {
                        nA++;
                    }
                } else {
                    b[0] = i;
                    hpB = D_80159990[i].unkAA;
                    hitsB = D_8009FDEC.unkC[i][i];
                    scoreB = D_80159218[i];
                    if (!(D_80159990[i].unk82 & 3)) {
                        nB++;
                    }
                }
            }
            if (D_80097EC0 & 0x22000) {
                if (D_80097EC0 & D_8014636C[i]) {
                    a[x++] = i;
                    hpA += D_80159990[i].unkAA;
                    hitsA += D_8009FDEC.unkC[i][i];
                    scoreA += D_80159218[i];
                    if (!(D_80159990[i].unk82 & 3)) {
                        nA++;
                    }
                } else {
                    b[y++] = i;
                    hpB += D_80159990[i].unkAA;
                    hitsB += D_8009FDEC.unkC[i][i];
                    scoreB += D_80159218[i];
                    if (!(D_80159990[i].unk82 & 3)) {
                        nB++;
                    }
                }
            }
        }
    }
    if (kind == 0x80000) {
        if (D_80097EC0 & 0x8000) {
            switch (nA) {
            case 0:
                func_80118A20(none, none, 0x81400, 0);
                return 1;
            case 1:
                func_80118A20(a, b, 0x80400, 0);
                return 1;
            default:
                func_80118A20(none, b, kind, 0);
                return 0;
            }
        } else if (D_80097EC0 & 0x4000) {
            if (who == 1) {
                func_80118A20(a, b, 0x80400, 0);
                return 1;
            }
            switch (nA) {
            case 0:
                func_80118A20(none, none, 0x81400, 0);
                return 1;
            case 1:
                func_80118A20(a, b, 0x80400, 0);
                return 1;
            default:
                func_80118A20(none, b, kind, 0);
                return 0;
            }
        } else if (D_80097EC0 & 0x1000) {
            if (nA == nB) {
                func_80118A20(none, none, 0x101400, 1);
            } else if (nA < nB) {
                func_80118A20(a, b, 0x80400, 1);
            } else {
                func_80118A20(b, a, 0x80400, 1);
            }
            return 1;
        } else if (D_80097EC0 & 0x22000) {
            if (nA != 0 && nB != 0) {
                func_80118A20(none, none, 0x101400, 1);
                return 1;
            }
            if (nA == 0) {
                func_80118A20(a, b, 0x80400, 1);
            }
            if (nB == 0) {
                func_80118A20(b, a, 0x80400, 1);
            }
            return 1;
        }
    }
    if (kind == 0x8000) {
        p1 = none;
        p2 = none;
        if ((D_80097EC0 & 0x4000) || (!(D_80097EC0 & 0x200000) && !(D_800A9950 & 0x80000))) {
            kind = 0x9400;
        } else if (D_800A9950 & 0x80000) {
            if (D_80097EC0 & 0x8000) {
                for (i = 0; i < 2; i++) {
                    for (j = i + 1; j < 3; j++) {
                        if (score[i] < score[j]) {
                            score[3] = score[j];
                            score[j] = score[i];
                            score[i] = score[3];
                            a[3] = a[j];
                            a[j] = a[i];
                            a[i] = a[3];
                        }
                    }
                }
                scoreA = score[0];
                scoreB = score[1];
                b[0] = a[1];
                a[1] = -1;
            }
            if (scoreA == scoreB) {
                kind |= 0x1400;
                p1 = p2 = none;
            } else {
                kind |= 0x1000400;
                p1 = a;
                p2 = b;
                if (scoreA < scoreB) {
                    p1 = b;
                    p2 = a;
                }
            }
        } else {
            p1 = a;
            p2 = b;
            if (D_80097EC0 & 0x8000) {
                a[0] = best;
                a[1] = -1;
                b[0] = worst;
                b[1] = -1;
                hpA = D_80159990[best].unkAA;
                hpB = D_80159990[worst].unkAA;
                hitsA = D_8009FDEC.unkC[best][best];
                hitsB = D_8009FDEC.unkC[worst][worst];
            }
            kind = 0x8C00;
            lose = 0;
            if (hpA == hpB) {
                if (hitsA == hitsB) {
                    lose = func_8012E040(0x1F4) != 0;
                } else if (hitsA < hitsB) {
                    lose++;
                }
            } else {
                lose = hpA < hpB;
            }
            if (lose) {
                p1 = b;
                p2 = a;
            }
        }
        func_80118A20(p1, p2, kind, 1);
    }
    return 1;
}
