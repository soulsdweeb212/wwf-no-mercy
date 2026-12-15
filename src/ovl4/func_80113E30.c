/* func_80113E30: sets up a match. With arg0 = 0 it loads the match's tables and clears the men; with 1 it only moves the
 * men to another arena (D_80159670) and runs phase 0 of func_80114514. Suggested name: initMatch(arenaChange).
 *
 * The resources 0x1EE, 0x1F0, 0x1F2 to 0x1F7, 0x1EF and 0x1F1, in this order, are the first ones that every match loads
 * (also seen in an emulator).
 *
 * Who plays each man: D_8016B9D0[slot] = D_800A6028[slot] (from the menus: 1 to 4 a controller, 0 the computer, -1
 * empty); func_80115000 then turns it into the port that man reads. */
#include "common.h"

typedef struct { s32 a, b, c, d; } FileInfo;
typedef struct Move { char pad0[0x24]; } Move;
typedef struct Looks {
    char pad0[0x2E];
    s16 unk2E;
    char pad30[3];
    u8 unk33;
    char pad34[0xC];
} Looks;                                /* 0x40 */
typedef struct Man {
    char pad0[0xE9];
    u8 unkE9;
    char padEA[7];
    u8 unkF1;
    char padF2[0x1F2];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x70];
} Man;                                  /* 0x358 */
typedef struct { char pad0[8]; Looks unk8[4]; } S8009FE70;
typedef struct { char pad0[0x6C]; s32 unk6C[4]; s32 unk7C; s8 unk80; } S8009FDEC;
typedef struct { char pad0[0x70]; s32 unk70[4]; char pad80[8]; Move unk88[1]; } S800A5FB8;
typedef struct { char pad0[0x10]; Move unk10[6][20]; } S80090B90;
typedef struct { u8 unk0; char pad1[0x17]; s32 unk18; } Rec;
typedef struct { char pad0[0x244C]; Rec unk244C[4]; } S800A1974;
typedef struct { char pad0[4]; s16 unk4[4]; } S8009ED0C;

extern Man D_80159990[];
extern S8009FE70 D_8009FE70;
extern S8009FDEC D_8009FDEC;
extern S800A5FB8 D_800A5FB8;
extern S80090B90 D_80090B90;
#ifdef TARGET_PC
/* PC: D_800A1974 names an address before the object at D_800A3DC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_800A3DC0[];
#define D_800A1974 (*(S800A1974 *)((uptr)D_800A3DC0 - 0x244C))
#else
extern S800A1974 D_800A1974;
#endif
extern S8009ED0C D_8009ED0C;
extern s32 D_80097EC0;
extern u8 D_8009ED20[];
#ifdef TARGET_PC
/* PC: D_800A10F1 is inside the object at D_800A10E4. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A10E4[];
#define D_800A10F1 (*(u8 *)(D_800A10E4 + 0xD))
#else
extern u8 D_800A10F1;
#endif
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern u8 D_800BD5A0;
extern s32 D_80150A60;
extern s32 D_801591FC;
extern s32 D_80159218[];
extern u64 D_80159228[];
extern s16 D_8015961C[];
extern s32 D_80159628;
extern s32 D_80159670;
extern s16 D_8015A700[];
extern Move D_80162A90[];
extern s32 D_8016B340;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8016B344 */
extern Move *D_8016B344;
#endif
extern s32 D_8016B348;
extern s16 D_8016B570[];
extern void *D_8016B57C;
extern u8 D_8016B598;
extern u8 D_8016B599;
extern s16 D_8016B920[];
extern u8 D_8016B928;
extern s16 D_8016B9CC;
extern s32 D_8016B9D0[];

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_80003C94 */
void *func_800007D4(s32);
FileInfo func_80003C94(u16, void *);
#endif
void func_80114348(void);
void func_80114514(void);
void func_80114CC4(Man *, s32, s32);
void func_8012DAF0(void);
void func_8012DF70(s32);

void func_80113E30(s32 arg0) {
    s32 i;

    D_801591FC = 0;
    D_8016B928 = 0x7F;
    func_8012DAF0();
    if (arg0 == 0) {
        D_8016B57C = func_800007D4(0x2BF20);
        D_8016B344 = func_800007D4(D_80150A60 * 0x24);
        D_8016B340 = D_800BD5A0;
        D_80159628 = D_800A10F1;
        D_80159670 = D_800A10F1;
        D_8016B348 = D_800A10F1;
        func_8012DF70((D_800A4038[0] + D_800A4038[1] + D_800A4038[2] + D_800A4038[3]) & 0x1F);
        D_8016B9CC = 0;
        D_8016B599 = 0;
        D_8016B598 = 0;
        if (D_80097EC0 & 0x2000000) {
            D_8009FDEC.unk80 = 7;
            for (i = 0; i < 4; i++) {
                D_8009ED0C.unk4[i] = 3;
            }
        }
        D_80097EC0 &= ~0x4000000;
        if ((D_80097EC0 & 0x4000) && D_8009ED20[4] != 0) {
            D_80097EC0 |= 0x4000000;
        }
        for (i = 0; i < 4; i++) {
            D_8016B570[i] = D_800A4038[i];
            D_8016B920[i] = D_800A4038[i];
            D_8015961C[i] = D_800A8958[i];
            bzero(&D_80159990[i], 0x358);
        }
        func_80003C94(0x1EE, D_800A5FB8.unk88);
        func_80003C94(0x1F0, D_8015A700);
        func_80003C94(0x1F2, D_80090B90.unk10[0]);
        func_80003C94(0x1F3, D_80090B90.unk10[1]);
        func_80003C94(0x1F4, D_80090B90.unk10[2]);
        func_80003C94(0x1F5, D_80090B90.unk10[3]);
        func_80003C94(0x1F6, D_80090B90.unk10[4]);
        func_80003C94(0x1F7, D_80090B90.unk10[5]);
        func_80003C94(0x1EF, D_8016B344);
        func_80003C94(0x1F1, D_80162A90);
        func_80114348();
        for (i = 0; i < 4; i++) {
            D_80159990[i].unkE9 = 0;
            D_80159990[i].unkF1 = 0;
            D_80159990[i].unk2E4 = PTR_SLOT(&D_8009FE70.unk8[i]);
            if (D_8016B920[i] != -1) {
                func_80114CC4(&D_80159990[i], D_8016B920[i], D_8015961C[i]);
            }
            if ((D_80097EC0 & 0x11000) == 0x1000) {
                if (!(D_80097EC0 & 0x80000)) {
                    if (i >= 2) {
                        if (!(D_80097EC0 & 0x400000) && D_8009FE70.unk8[i & 1].unk2E == D_8016B570[i] && D_8009FE70.unk8[i & 1].unk33 == D_800A8958[i]) {
                            D_80159990[i].unkE9 = 1;
                        } else {
                            D_80159990[i].unkE9 = 2;
                            D_80159990[i].unkF1 = 2;
                        }
                    }
                }
            }
            if ((D_80097EC0 & 0x20000) && i == 3 && !(D_80097EC0 & 0x80000)) {
                D_80159990[i].unkE9 = 2;
                D_80159990[i].unkF1 = 2;
            }
        }
        for (i = 0; i < 4; i++) {
            D_8016B9D0[i] = D_800A5FB8.unk70[i];
            D_80159218[i] = 0;
            D_8009FDEC.unk6C[i] = -1;
            D_800A1974.unk244C[i].unk18 = i;
        }
        D_80159228[0] = 0;
        D_80159228[1] = 0;
        D_8009FDEC.unk7C = 0;
    } else {
        D_8016B598 |= 2;
        D_80159628 = D_80159670;
        func_80114514();
    }
}
