/* func_800D9990: runs a match: loads it, runs its frames until D_80151ED6 is set, and frees what it made. Suggested name:
 * runMatch(). func_800D9960 calls it again while D_80151EF0 is set.
 *
 *     D_80151ED6    1 = leave the loop. Set when D_8016B599 bit 0x80 is set and func_800E5750 has finished the fade
 *     D_80151EDC    what the pause menu func_800DAF18 returned; the match only moves while it is 0
 *     D_80151EDE    the controller that has paused the match, from 1; 0 = not paused
 *     D_80151EE2    not 0 = the match is being left without a decision: the frames until D_8016B599 bit 0x80 is set
 *
 * The pause menu's choices: 2 goes on; 3 starts the match again (D_80151EF0 = 1); 4 leaves it; 5 gives up a match with
 * D_80097EC0 bit 0x400000 and keeps the result (D_80151ED5 = 1). 3, 4 and 5 set D_80151EE2 to 60. The match goes on in
 * those frames, so a decision can still come and run phases 3 and 4 of func_80114514, but the result D_800A10E4 + 8 is set
 * to 0 at the end, except after 5. In the attract demo (bit 0x2000000) a button press sets D_80151EE2 to 5.
 *
 * Controllers:
 *   - At the start: func_80005DA4(0) (all rumble off) and func_80005BD8(0xF) (all four ports in use).
 *   - D_80151EE0, the ports that may pause: bit (controller - 1) for each man who has a controller (D_800A6028),
 *     all four when none has one; in a 0x80000 match shifted up one with bit 0 set. Only the first D_80151ED7 ports
 *     (the number of men) are looked at. So with one player, Start on controller 2 does not pause; with two it does
 *     (checked on the PC, and in Project64 with two players).
 *   - The pausing controller closes the menu with Start or B (0x5000).
 *   - func_80005818 once per pass of the loop and three times after it: a match of N frames makes N + 3 reads.
 *   - The pause menu's "start again" runs this function once more (func_800D9960): at that frame 4 reads happen, the
 *     3 after this loop and the new run's first (seen on the PC and in Project64).
 *   - All rumble is stopped (func_80005DA4(1)) after a move to another area (D_80151EF8, set by func_800DA2F0;
 *     func_80113E30(1)), and when func_800EE0B8 answers not 0, with a fade to black (role not looked up). */
#include "common.h"

typedef struct Pad {
    u8 pad0[6];
    u16 pressed;
    u8 pad8[4];
} Pad;

typedef struct S800A10E4 {
    u8 pad0[8];
    s32 unk8;
    u8 unkC;
    u8 unkD;
} S800A10E4;

typedef struct S800A5FB8 {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

extern Pad D_8009EDA0[];
extern s16 D_8009EDD4;
extern s32 D_80097EC0;
extern S800A10E4 D_800A10E4;
extern S800A5FB8 D_800A5FB8;
extern u8 D_8016B599;
extern s8 D_80151ED0;
extern s8 D_80151ED1;
extern s8 D_80151ED2;
extern s8 D_80151ED3;
extern s8 D_80151ED4;
extern s8 D_80151ED5;
extern s8 D_80151ED6;
extern s8 D_80151ED7;
extern s16 D_80151ED8;
extern s16 D_80151EDA;
extern s16 D_80151EDC;
extern s16 D_80151EDE;
extern s16 D_80151EE0;
extern s16 D_80151EE2;
extern s16 D_80151EE4;
extern s16 D_80151EE6;
extern s16 D_80151EE8;
extern s16 D_80151EEA;
extern u16 D_80151EEC;
extern s32 D_80151EF0;
extern s32 D_80151EF4;
extern s16 D_80151EF8;
extern s16 D_801594D0;
extern s16 D_801594D4;
extern s32 D_801594D8;

void func_800030F4(void);
void func_80005818(s16);
void func_80005BD8(s8);
void func_80005DA4(s8);
void func_8001692C(s16);
void func_80016B94(void);
void func_800176E8(s32);
void func_80017C64(s32, s16, s8);
void func_8002762C(s32, s32);
void func_800DAAE4(void);
void func_800DAE9C(s32);
s16 func_800DAF18(s16);
s16 func_800DBA88(void);
void func_800E1980(s32);
void func_800E1E60(s16);
void func_800E2110(void);
s16 func_800E2338(void);
s32 func_800E5750(s32, s32, s32, s32);
s32 func_800E57F8(s32, s32, s32, s32);
s32 func_800EE064(void);
s32 func_800EE0B8(void);
void func_80113E30(s32);
void func_801144E4(void);
void func_80114514(void);
s32 func_80131BA0(void);

void func_800D9990(void) {
    u32 i;

    D_80151ED8 = D_800A10E4.unkC;
    D_80151ED0 = 1;
    D_80151ED1 = 1;
    D_80151ED3 = 0x1E;
    D_80151ED4 = 0x5A;
    D_80151EDA = 0;
    D_80151ED2 = 0;
    D_80151EE8 = -1;
    D_80151EEA = -1;
    func_80017C64(0, 2, 0);
    for (i = 0; i < 4; i++) {
        func_8002762C(3, 2);
        func_800030F4();
    }
    func_80005DA4(0);
    func_80005BD8(0xF);
    func_80113E30(0);
    func_8001692C(0);
    func_800E1980(D_800A10E4.unkD);
    func_800DAAE4();
    D_80151ED7 = 1;
    D_80151EDC = 0;
    D_80151EDE = 0;
    D_80151ED5 = 0;
    D_80151ED6 = 0;
    D_80151EE2 = 0;
    D_80151EE4 = 0;
    D_80151EF8 = 0;
    D_80151EE6 = 0;
    D_801594D8 = 0;
    D_80151EEC = 0x12;
    if (D_80097EC0 & 0x6000) {
        D_80151ED7 = 4;
    } else {
        if (D_80097EC0 & 0x1000) {
            D_80151ED7 = 2;
        } else if (D_80097EC0 & 0x28000) {
            D_80151ED7 = 3;
        }
        if (D_80097EC0 & 0x80000) {
            D_80151ED7++;
        }
    }
    D_80151EE0 = 0;
    for (i = 0; i < D_80151ED7; i++) {
        if (D_800A5FB8.unk70[i] != 0) {
            D_80151EE0 |= 1 << (D_800A5FB8.unk70[i] - 1);
        }
    }
    if (D_80151EE0 == 0) {
        D_80151EE0 = 0xF;
    }
    if (D_80097EC0 & 0x80000) {
        D_80151EE0 = (D_80151EE0 << 1) | 1;
    }
    func_800030F4();
    while (D_80151ED6 == 0) {
        func_80005818(0);
        if (D_80151EDC == 0) {
            if (!(D_80097EC0 & 0x8000000)) {
                if (D_80151ED0 != 0) {
                    if (D_80151ED1 < 0) {
                        D_80151ED0 = func_800E57F8(0xFF, 0xFF, 0xFF, 8);
                    } else {
                        D_80151ED1--;
                    }
                }
                if ((D_8016B599 & 0x80) && func_800E5750(0xFF, 0xFF, 0xFF, 8) == 0) {
                    D_80151ED6 = 1;
                }
            } else if (D_8016B599 & 0x80) {
                D_80151ED6 = 1;
            }
            if (func_800EE0B8() != 0 && D_80151EF8 == 0) {
                if (D_80151EEC == 0) {
                    func_80005DA4(1);
                    func_800E5750(0, 0, 0, 0x20);
                } else {
                    D_80151EEC--;
                }
            }
            if (D_80151EF8 != 0) {
                if (func_800E5750(0, 0, 0, 0x30) == 0) {
                    D_80151EE6 = 1;
                    D_80151EF8 = 0;
                    func_800DAE9C(D_80151EF0);
                    func_800E2110();
                    func_80016B94();
                    D_801594D8 = 1;
                    func_80113E30(1);
                    func_8001692C(0);
                    func_800E1980(D_80151EF4);
                    func_800DAAE4();
                    D_801594D8 = 0;
                    D_80151EEC = 0x12;
                    func_80005DA4(1);
                }
            } else if (D_80151EE6 != 0) {
                D_80151EE6 = func_800E57F8(0, 0, 0, 0x20);
            }
            if (D_80151ED6 == 0) {
                func_80114514();
            }
        }
        if (!(D_80097EC0 & 0x8000000)) {
            D_80151EDC = func_800DAF18(D_80151EDE);
            if (D_80151EDC >= 2) {
                if (D_80151EDC != 2) {
                    if (D_80151EDC == 3) {
                        D_80151EF0 = 1;
                    } else if (D_80151EDC == 5) {
                        D_80151ED5 = 1;
                    }
                    D_80151EE2 = 0x3C;
                }
                D_80151EDE = 0;
            }
        }
        if (D_80151EE2 != 0) {
            if (D_80151EE2 > 1) {
                D_80151EE2--;
            } else {
                D_80151ED8 = 0;
                D_80151EDA = 0;
                D_8016B599 |= 0x80;
                func_8002762C(1, 0x3C);
            }
        } else if (!(D_80097EC0 & 0x8000000)) {
            if (D_80151EDE == 0) {
                if (D_80151ED0 == 0 && !(D_8016B599 & 0x80) && D_801594D4 == 0 && func_800EE064() == 0) {
                    if (!(D_80097EC0 & 0x2000000)) {
                        for (i = 0; i < D_80151ED7; i++) {
                            if (((D_80151EE0 >> i) & 1) && (D_8009EDA0[i].pressed & 0x1000)) {
                                D_80151EDE = i + 1;
                            }
                        }
                    } else {
                        for (i = 0; i < 4; i++) {
                            if (D_8009EDA0[i].pressed & 0xF03F) {
                                D_80151EE2 = 5;
                            }
                        }
                    }
                }
            } else if (D_8009EDA0[D_80151EDE - 1].pressed & 0x5000) {
                D_80151EDE = 0;
            }
        }
        if (D_80097EC0 & 0x8000000) {
            func_800176E8(0);
        } else {
            func_800E1E60(D_80151EDC);
            if (D_80151ED2 != 0) {
                if (D_801594D0 != 0) {
                    if (D_8009EDD4 != 0 && func_80131BA0() != 0) {
                        D_8009EDD4 = 0;
                    }
                    if (D_80151ED5 != 0 || D_80151EE2 != 0) {
                        D_80151EDA = 0;
                    } else if (D_80151ED4 > 0) {
                        D_80151ED4--;
                    } else {
                        D_80151EDA = func_800DBA88();
                    }
                    D_80151ED3 = 8;
                } else {
                    D_80151EDA = func_800E2338();
                    if (D_80151EDA < 0) {
                        if (D_80151EEA < 0) {
                            D_80151EDA = D_80151ED8;
                        } else {
                            D_80151EEA--;
                            D_80151EDA = D_80151EE8;
                        }
                        D_80151ED3 = 0x1E;
                    } else {
                        D_80151EEA = 0x12C;
                        D_80151EE8 = D_80151EDA;
                        D_80151ED3 = 8;
                    }
                }
                func_80017C64(D_80151EDA, D_80151ED3, -0x80);
            } else if (D_801594D4 == 0) {
                D_80151ED2 = 1;
                D_80151EDA = D_80151ED8;
            }
        }
    }
    if (!(D_80097EC0 & 0x8000000)) {
        if (D_80151ED5 == 0 && D_80151EE2 != 0) {
            D_800A10E4.unk8 = 0;
        }
        func_800176E8(0);
        if (D_80151EDA < 0x16) {
            func_80017C64(0, 0, 0);
            func_8002762C(3, 2);
        }
    }
    if (D_80097EC0 & 0x2000000) {
        func_8002762C(3, 4);
        func_800030F4();
    }
    func_80005DA4(1);
    for (i = 0; i < 3; i++) {
        func_80005818(0);
        func_800030F4();
    }
    func_801144E4();
    func_800DAE9C(D_80151EF0);
    func_800E2110();
    func_80016B94();
}
