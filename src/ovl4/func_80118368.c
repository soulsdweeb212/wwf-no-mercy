/* func_80118368 - name: readManInput(slot)
 *
 * Once a frame per man: copies the held and pressed buttons and the stick of port D_8016B9D0[slot] (func_80115000)
 * from D_8009EDA0 into the man's input record D_80159540[slot], through the button map func_80132940. Not in the
 * attract demo (D_80097EC0 bit 0x2000000).
 * Z pressed while a C button is held switches the man between the computer and the player (man +0xE9 bit 0x08), in
 * the kinds of match that allow it. When bit 0x08 is set, the brain func_800F03F0 then replaces the input.
 * Then +8 of the record says whether the stick is pushed past 40, and the man's move goes on (func_800E5890).
 *
 * Worth knowing: a press does not always matter. In a recorded match one A press at frame 1000 changed nothing, while
 * the same press at frame 1200 started a move at frame 1201 (seen in Project64 and on the PC; inferred: at 1000 the
 * man was in a state that ignores A). A test that changes one read to prove a difference must pick a read that
 * matters. */
#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x68];
    u16 unk80;
    char pad82[6];
    u16 unk88;
    char pad8A[0x16];
    s16 unkA0;
    char padA2[2];
    s16 unkA4;
    s16 unkA6;
    char padA8[0x41];
    u8 unkE9;
    char padEA[0x20C];
    u8 unk2F6;
    u8 unk2F7;
    char pad2F8[4];
    u8 unk2FC;
    char pad2FD[0x5B];
} Man;                                  /* 0x358 */

/* what one man's buttons are this frame */
typedef struct Pad {
    u16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s8 unk8;
    char pad9[0x2F];
} Pad;                                  /* 0x38 */
/* what one controller does this frame */
typedef struct Controller {
    char pad0[4];
    u16 held;
    u16 pressed;
    char pad8[2];
    u8 stickX;
    u8 stickY;
} Controller;                           /* 0xC */
typedef struct Brain {
    s32 unk0;
    char pad4[8];
    u16 unkC;
    u16 unkE;
    char pad10[2];
    u8 unk12;
    u8 unk13;
    char pad14[0x9C];
} Brain;                                /* 0xB0 */
typedef struct { u8 unk0; u8 unk1; char pad2[0x1A]; } Rec;
typedef struct { char pad0[0x244C]; Rec unk244C[4]; } S800A1974;

extern Man D_80159990[];
#ifdef TARGET_PC
/* PC: D_80159540 is inside the object at D_80159518. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80159518[];
#define D_80159540 ((Pad *)(D_80159518 + 0x28))
#else
extern Pad D_80159540[];
#endif
extern Controller D_8009EDA0[];
extern Brain D_801596C0[];
#ifdef TARGET_PC
/* PC: D_800A1974 names an address before the object at D_800A3DC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_800A3DC0[];
#define D_800A1974 (*(S800A1974 *)((uptr)D_800A3DC0 - 0x244C))
#else
extern S800A1974 D_800A1974;
#endif
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern u16 D_8016B9CC;
extern s32 D_8016B9D0[];

void func_800E5890(s32);
void func_800F03F0(s8);
s32 func_8012E0DC(s32);
void func_801300F0(Man *);
void func_80130180(Man *);
void func_80132940(s32, u16 *);
void func_80132A48(s32);

void func_80118368(s32 n) {
    s32 port;
    s32 toggle;
    s32 frame;

    if (D_80159990[n].unkA0 != -1) {
        if (!(D_80097EC0 & 0x2000000)) {
            port = D_8016B9D0[n];
            D_80159540[n].unk0 = D_8009EDA0[port].held;
            D_80159540[n].unk2 = D_8009EDA0[port].pressed;
            func_80132940(port, &D_80159540[n].unk0);
            func_80132940(port, &D_80159540[n].unk2);
            D_80159540[n].unk4 = (s8) D_8009EDA0[port].stickX;
            D_80159540[n].unk6 = (s8) D_8009EDA0[port].stickY;
            toggle = 0;
            if ((D_8009EDA0[port].pressed & 0x2000) && (D_8009EDA0[port].held & 0xF)) {
                toggle = 1;
            }
            if (toggle) {
                if ((D_80097EC0 & 0x1000) && !(D_8016B9CC & 1) && (!(D_80159990[n].unkE9 & 3) || (D_80097EC0 & 0x400000))) {
                    toggle = 0;
                }
                if (D_80097EC0 & 0x3A000) {
                    if (!(D_8016B9CC & 1)) {
                        toggle = 0;
                    }
                }
                if ((D_80097EC0 & 0x4000) && !(D_8016B9CC & 1) && ((D_80097EC0 & 0x600000) || (D_800A9950 & 0x100000))) {
                    toggle = 0;
                }
                if (toggle) {
                    if (D_80159990[n].unkE9 & 8) {
                        D_80159990[n].unkE9 &= ~8;
                    } else {
                        D_80159990[n].unkE9 |= 8;
                        D_801596C0[n].unk0 = 0;
                    }
                    if (D_80097EC0 & 0x4000) {
                        if (D_80159990[n].unkE9 & 8) {
                            D_800A1974.unk244C[n].unk1 = 1;
                        } else {
                            D_800A1974.unk244C[n].unk0 = 1;
                        }
                    }
                }
            }
        }
        if (D_80159990[n].unkE9 & 8) {
            if (D_80159990[n].unk14 != 0xA3) {
                do {
                    func_800F03F0(n);
                } while (D_80159990[n].unk88 & 1);
                D_80159540[n].unk0 = D_801596C0[n].unkC;
                D_80159540[n].unk2 = D_801596C0[n].unkE;
                D_80159540[n].unk4 = (s8) D_801596C0[n].unk12;
                D_80159540[n].unk6 = (s8) D_801596C0[n].unk13;
            } else {
                D_80159540[n].unk0 = 0;
                D_80159540[n].unk2 = 0;
                D_80159540[n].unk4 = 0;
                D_80159540[n].unk6 = 0;
            }
        }
        if (func_8012E0DC(D_80159540[n].unk4) > 0x28 || func_8012E0DC(D_80159540[n].unk6) > 0x28) {
            D_80159540[n].unk8 = 1;
        } else {
            D_80159540[n].unk8 = 0;
        }
        func_80132A48(n);
        do {
            func_800E5890(n);
        } while (D_80159990[n].unk88 & 1);
        frame = D_80159990[n].unkA4;
        if (frame == 0) {
            frame = 1;
        }
        if (D_80159990[n].unk80 & 1) {
            if (frame >= D_80159990[n].unk2FC) {
                if (D_80159990[n].unkA6 != 0x30E7 && D_80159990[n].unkA6 != 0x31C9) {
                    D_80159990[n].unk80 |= 8;
                    func_80130180(&D_80159990[n]);
                    func_801300F0(&D_80159990[n]);
                }
            }
        } else {
            if (frame >= D_80159990[n].unk2FC) {
                if (D_80159990[n].unkA6 != 0x30E7 && D_80159990[n].unkA6 != 0x31C9) {
                    D_80159990[n].unk80 |= 8;
                    func_80130180(&D_80159990[n]);
                    func_801300F0(&D_80159990[n]);
                }
            }
            if (!(D_80159990[n].unk80 & 8)) {
                if (frame >= D_80159990[n].unk2F6 && frame <= D_80159990[n].unk2F7) {
                    D_80159990[n].unk80 |= 1;
                }
            }
        }
        D_80159990[n].unk88 |= 2;
    }
}
