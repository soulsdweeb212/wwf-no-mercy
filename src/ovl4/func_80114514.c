/* func_80114514: runs one frame of the match, by its phase D_801591FC. Suggested name: updateMatch().
 *
 *     0    set-up; also run by func_80113E30(1) when the men move to another arena
 *     1    31 frames before the match runs (D_801591E0 counts down from 30)
 *     2    the match, until func_80116AC4 (the time limit), func_801166B8 or func_80116CDC reports a decision
 *     3    one frame: func_80119C28 looks up the winner
 *     4    after the decision, until D_8016B599 bit 0x80 tells func_800D9990 to fade out and leave
 *
 * In phase 4, D_801591E4 counts the frames, from 0, or from 150 with D_8016B599 bit 0x10. From 91 on, a new press of A, B,
 * Start or a C button (0xD00F) on any of the four pads counts:
 *     - without D_80162A7C bit 0x100 a press ends the phase, and the phase ends by itself when the counter passes 270;
 *     - with it (func_8013111C sets it) the phase waits for a press. The first one sets bit 1, with which func_8013092C
 *       starts the replay of the decision (func_8013140C, while bit 2 is set); a press during the replay ends the phase.
 * The attract demo (D_80097EC0 bit 0x2000000) takes no press here and ends when the counter passes 180. At the end, each
 * man's health and body values go to D_80097EC0 + 0xF8, unless the match was left by the pause menu (D_8015920C). */
#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x88];
    s16 unkA0;
    char padA2[8];
    s16 unkAA;
    char padAC[0x3B];
    u8 unkE7;
    char padE8;
    u8 unkE9;
    char padEA[9];
    u8 unkF3;
    char padF4[0x1D0];
    f32 unk2C4[5];
    char pad2D8[0x80];
} Man;                                  /* 0x358 */
typedef struct { s32 unk0, unk4, unk8; } Timer;
typedef struct { char pad0[6]; u16 unk6; char pad8[4]; } Pad;
typedef struct {
    s32 unk0;
    char pad4[0xF4];
    u8 unkF8[4][8];
} Match;
typedef struct { char pad0[0x28]; s16 unk28; } S800A875C;

extern Man D_80159990[];
extern Match D_80097EC0;
extern Pad D_8009EDA0[];
extern S800A875C D_800A875C;
extern s32 D_80146350[];
extern s32 D_801591E0;
extern s32 D_801591E4;
extern s32 D_801591E8;
extern s32 D_801591FC;
extern s32 D_80159208;
extern s32 D_8015920C;
extern s16 D_801594D2;
extern Timer D_801595F8;
extern s32 D_80159628;
extern s32 D_80162A7C;
extern u8 D_8016B598;
extern u8 D_8016B599;
extern u16 D_8016B650;
extern Timer D_8016B930;

void func_800159FC(s16, s16);
void func_800DBB80(s16);
void func_800DDA6C(void);
void func_800E0158(void);
void func_800E1454(s16, s16);
void func_80115000(void);
void func_801163C4(void);
s32 func_801166B8(s32);
s32 func_80116AC4(void);
s32 func_80116CDC(u16);
void func_80117F28(s32);
s32 func_80119C28(void);
void func_8011D400(void);
void func_801308FC(void);
void func_8013140C(void);
void func_80138E80(Timer *, s32, s32);
void func_8014012C(s32);
void func_80142620(void);

void func_80114514(void) {
    s32 i;

    switch (D_801591FC) {
    case 0:
        if (D_8016B598 & 2) {
            D_8016B650 &= ~0x800;
            func_801308FC();
            func_8014012C(0);
        } else {
            func_80117F28(0);
            D_800A875C.unk28 = 0;
            D_8016B650 = 0;
            D_8015920C = 0;
            func_801308FC();
            func_80138E80(&D_8016B930, 0, 0);
            func_80138E80(&D_801595F8, 0, 0);
            func_801166B8(0);
            func_8014012C(0);
            func_80142620();
        }
        func_800E0158();
        func_80115000();
        D_801591E0 = 0x1E;
        D_8016B598 &= 0xE7;
        D_801591FC++;
        break;
    case 1:
        if (D_801591E0 == 0x1E) {
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkA0 == -1) {
                    if (D_80159990[i].unkE9 & 2) {
                        func_800159FC(i, 0);
                    }
                } else if (D_80159990[i].unk14 == 0xA3) {
                    func_800159FC(i, 0);
                }
            }
        }
        if (D_801591E0 == 0x1C) {
            D_8016B598 |= 0x10;
        }
        func_80117F28(1);
        D_801591E0--;
        if (D_801591E0 < 0) {
            D_8016B598 |= 8;
            D_8016B598 &= ~4;
            if (D_8016B598 & 2) {
                D_8016B598 &= ~2;
            } else {
                D_8016B598 |= 1;
                func_800E1454(9, 0);
                func_800DDA6C();
            }
            D_801591FC++;
        }
        break;
    case 2:
        if (D_80162A7C & 2) {
            func_8013140C();
            break;
        }
        func_8011D400();
        func_80117F28(1);
        func_801163C4();
        if (func_80116AC4() || func_801166B8(2) || func_80116CDC(8) || func_80116CDC(0x40) || func_80116CDC(0x20)
            || func_80116CDC(0x10) || func_80116CDC(0x100) || func_80116CDC(0x200) || func_80116CDC(0x400)
            || func_80116CDC(0x800) || func_80116CDC(0x1000)) {
            D_801591FC++;
        }
        break;
    case 3:
        D_801591E8 = func_80119C28();
        if (D_8016B599 & 0x10) {
            D_801591E4 = 150;
        } else {
            D_8016B599 |= 0x40;
            D_801591E4 = 0;
        }
        func_80117F28(1);
        D_801591FC++;
        break;
    case 4:
        if (!(D_8016B599 & 0x10)) {
            if ((D_8016B599 & 0x20) && D_80159628 < 10) {
#ifdef TARGET_PC
                /* PC: D_801591E8 is -1 when no man won. The N64 then reads the word before the table, whose low 16 bits
                 * are 0, and D_801594D2 takes no more than those. The PC has another variable there. */
                D_801594D2 = ((D_801591E8 >= 0) ? D_80146350[D_801591E8] : 0) | 0x20;
#else
                D_801594D2 = D_80146350[D_801591E8] | 0x20;
#endif
            }
            if (D_80162A7C & 2) {
                func_8013140C();
            } else {
                func_80117F28(1);
            }
        } else {
            func_80117F28(1);
        }
        D_801591E4++;
        if (D_801591E4 == 90) {
            func_800DBB80(D_80159208);
        }
        if (D_801591E4 > 90) {
            if (D_80097EC0.unk0 & 0x2000000) {
                if (D_801591E4 > 180) {
                    D_801591E4 = 30000;
                }
            } else {
                if (D_801591E4 > 270) {
                    if (!(D_80162A7C & 0x100)) {
                        D_801591E4 = 30000;
                    } else {
                        D_801591E4 = 271;
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (D_8009EDA0[i].unk6 & 0xD00F) {
                        if (!(D_80162A7C & 2)) {
                            if (D_80162A7C & 0x100) {
                                D_80162A7C |= 1;
                                D_8016B599 &= ~0x20;
                            } else {
                                D_801591E4 = 30000;
                            }
                        } else {
                            D_801591E4 = 30000;
                        }
                    }
                }
            }
        }
        if (D_801591E4 >= 30000) {
            D_8016B599 |= 0x80;
            if (D_8015920C == 0) {
                for (i = 0; i < 4; i++) {
                    D_80097EC0.unkF8[i][0] = D_80159990[i].unkAA;
                    D_80097EC0.unkF8[i][1] = D_80159990[i].unk2C4[0];
                    D_80097EC0.unkF8[i][4] = D_80159990[i].unk2C4[1];
                    D_80097EC0.unkF8[i][2] = D_80159990[i].unk2C4[2];
                    D_80097EC0.unkF8[i][3] = D_80159990[i].unk2C4[3];
                    D_80097EC0.unkF8[i][5] = D_80159990[i].unk2C4[4];
                    D_80097EC0.unkF8[i][7] = D_80159990[i].unkE7;
                    D_80097EC0.unkF8[i][6] = 0;
                    if (D_80159990[i].unkF3 & 2) {
                        D_80097EC0.unkF8[i][6] = 1;
                    }
                }
            }
        }
        break;
    }
}
