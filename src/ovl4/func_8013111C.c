/* func_8013111C: prepares the replay of a decision: man is the winner, other the loser, kind how the match ended. It sets
 * D_80162A7C bit 0x100, with which func_80114514 waits for a button after the match, and one bit more for the kind;
 * the replay's first frame depends on the kind. Suggested name: setDecisionReplay(man, other, kind).
 *
 * Its only caller is func_80116CDC, for a decision that one man wins over another (a pin or a submission, for example). The
 * time limit (func_80116AC4) does not come here. Does nothing in the attract demo (D_80097EC0 bit 0x2000000). */
#include "common.h"

typedef struct Man {
    char pad0[0x94];
    u16 unk94;
    char pad96[0xC];
    s16 unkA2;
    char padA4[0x2B4];
} Man;                          /* 0x358 */

extern Man D_80159990[4];
extern s32 D_80097EC0;
extern s32 D_80162A7C;
#ifdef TARGET_PC
/* PC: these names are inside the object at D_801593F0. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern s32 D_801593F0[11];
#define D_801593F0 D_801593F0[0]
#define D_801593F4 (&D_801593F0)[1]
#define D_801593F8 (&D_801593F0)[2]
#define D_801593FC (&D_801593F0)[3]
#define D_80159400 (&D_801593F0)[4]
#define D_80159404 ((s32 *)((u8 *)&D_801593F0 + 0x14))
#define D_8015940C (&D_801593F0)[7]
#define D_80159414 (&D_801593F0)[9]
#else
extern s32 D_801593F0;
extern s32 D_801593F4;
extern s32 D_801593F8;
extern s32 D_801593FC;
extern s32 D_80159400;
extern s32 D_80159404[];        /* one value, but the ROM takes its address like an array element */
extern s32 D_8015940C;
extern s32 D_80159414;
#endif

void func_8013111C(s32 man, s32 other, u32 kind) {
    if (D_80097EC0 & 0x2000000) {
        return;
    }
    D_801593F0 = man;
    D_801593F4 = other;
    D_801593FC = 9999;
    D_80159414 = 3;
    D_80162A7C |= 0x100;
    switch (kind) {
    case 0x10000:
        D_80162A7C |= 0x200;
        if (D_80159990[other].unk94 & 0x80) {
            D_80159400 = -0x87;
            D_80159404[0] = D_801593F8 + 3;
        } else {
            D_80159400 = -0x87;
            D_80159404[0] = D_801593F8 - 0x5A;
        }
        break;
    case 0x2000:
        D_80162A7C |= 0x400;
        D_80159400 = -0x87;
        D_80159404[0] = D_801593F8 + D_80159990[man].unkA2 + 3;
        break;
    case 0x4000:
        D_80162A7C |= 0x800;
        if (D_80097EC0 & 0x2000) {
            D_80159400 = -0xB4;
            D_80159404[0] = D_801593F8 + D_80159990[man].unkA2 + 3;
        } else {
            D_80159400 = -0x96;
            D_80159404[0] = D_801593F8 - 0x3C;
        }
        break;
    case 0x20000:
        D_80162A7C |= 0x1000;
        D_80159400 = -0x3C;
        D_80159404[0] = D_801593F8 + D_80159990[man].unkA2 + 3;
        break;
    case 0x40000:
        D_80162A7C |= 0x2000;
        D_80159400 = -0x96;
        D_80159404[0] = D_801593F8 + D_80159990[man].unkA2 + 6;
        break;
    }
    if (D_80159404[0] >= 600) {
        D_80159404[0] -= 600;
    }
    if (D_80159404[0] < 0) {
        if (D_80162A7C & 0x80000) {
            D_80159404[0] += 600;
        } else {
            D_80159404[0] = 0;
        }
    }
    D_8015940C = D_80159404[0];
}
