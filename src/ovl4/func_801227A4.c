#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Looks { char pad0[2]; s8 unk2; } Looks;
typedef struct Move { char pad0[9]; s8 unk9; s8 unkA; char padB[0x15]; s32 unk20; } Move;
typedef struct Man {
    char pad0[0xC];
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    char pad18[0x6A];
    u16 unk82;
    char pad84[0x6];
    u16 unk8A;
    char pad8C[0x6];
    u16 unk92;
    char pad94[0xA];
    s16 unk9E;
    char padA0[0x36];
    u16 unkD6;
    char padD8[0xA];
    s8 unkE2;
    char padE3[0x6];
    u8 unkE9;
    char padEA[0x4];
    u8 unkEE;
    char padEF[0x4];
    u8 unkF3;
    char padF4[0x1F0];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x7];
    u8 unk2EF;
    char pad2F0[0x14];
    s8 unk304;
    char pad305[0x3];
    s16 unk308;
    char pad30A[0x6];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                          /* 0x358 */
typedef struct Setup {
    char pad0[0xD4];
    u16 unkD4[0x1BA];
} Setup;                        /* 0x448 */

#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C ((Setup *)((uptr)D_8008FA70 - 0xD4))
#else
extern Setup D_8008F99C[];
#endif
extern s32 D_80097EC0;
extern s32 D_800A9950;

s32 func_801128C8(Man *, Man *, s32);
void func_800EB730(Man *, s32);

#ifdef TARGET_PC /* on PC, void pointers: the callers pass pointers to record types of their own */
s32 func_801227A4(void *arg0, void *arg1, void *arg2, s32 mode) {
    Man *a = arg0;
    Man *b = arg1;
    Man *c = arg2;
#else
s32 func_801227A4(Man *a, Man *b, Man *c, s32 mode) {
#endif
    u16 flags = 0;

    c->unkD6 = D_8008F99C[a->unk304].unkD4[a->unk308];
#ifdef TARGET_PC
    /* PC: the same text on more lines, because the handle macros make it longer. */
    if ((D_800A9950 & 0x800) && SLOT_PTR(Move, a->unk310)->unk9 != 0 && SLOT_PTR(Looks, c->unk2E4)->unk2 != 0 &&
        b->unkC != c->unk9E && b->unk9E != c->unk9E &&
        func_801128C8(b, c, 4)) {
#else
    if ((D_800A9950 & 0x800) && a->unk310->unk9 != 0 && c->unk2E4->unk2 != 0 && b->unkC != c->unk9E && b->unk9E != c->unk9E &&
        func_801128C8(b, c, 4)) {
#endif
        if (D_800A9950 & 0x1000) {
            if ((b->unkE9 & c->unkE9 & 0x10) || ((b->unkE9 & 4) && (c->unkE9 & 0x10))) {
                flags = (D_80097EC0 & 0x80000) ? 2 : 0x82;
            } else if (!(c->unkE9 & 0x10) && !(c->unkF3 & 2)) {
                flags |= 2;
            }
        } else if (!(c->unkF3 & 2)) {
            flags |= 2;
        }
    }
    if (SLOT_PTR(Move, a->unk310)->unkA != 0 && !(c->unk82 & 2) && !(c->unkEE & 4) && func_801128C8(b, c, 5)) {
        flags |= 1;
        if (b->unkEE & 4) {
            flags |= 0x20;
        }
        if (!(D_800A9950 & 1) || (D_80097EC0 & 0x80000) || ((c->unk82 & 0x3C4) && !(D_800A9950 & 0x4000)) ||
            !(b->unkE9 & c->unkE9 & 0x10) || b->unkC == c->unk9E || b->unk9E == c->unk9E) {
            flags |= 0x40;
        }
    }
    if (flags & 3) {
        switch (mode) {
        case 0:
            if (c->unk14 == 0x18) {
                flags |= 4;
            }
            break;
        case 1:
            flags |= 8;
            break;
        case 2:
            c->unkE2 = c->unk2EF;
            if (c->unkE2 >= 0x14) {
                flags |= 8;
                if (c->unkE2 & 1) {
                    c->unk8A |= 1;
                } else {
                    c->unk8A &= ~1;
                }
            }
            break;
        }
        c->unk92 = flags;
        func_800EB730(c, (flags & 2) ? 0x2F : 0x2E);
        return 1;
    }
    return 0;
}
