#include "common.h"

typedef struct Ball {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x20 - 0xC];
    u16 unk20;
    u8 pad22[0x44 - 0x22];
    f32 pos[3];
} Ball;
typedef struct W {
    u8 pad0[0x82];
    u16 unk82;
    u8 pad84[0x9E - 0x84];
    s16 unk9E;
} W;
typedef struct St {
    u8 pad0[0x42];
    s16 unk42;
    u8 pad44[0x48 - 0x44];
    s32 unk48;
    u16 unk4C;
    u8 pad4E[0x50 - 0x4E];
    s16 unk50;
} St;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern W *D_80159618;
#ifdef TARGET_PC
/* PC: D_8016B248 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016B248 (*(Ball *)(D_8016AE10 + 0x438))
#else
extern Ball D_8016B248;
#endif
extern u8 D_80145A00[];
extern f64 D_8014F838;
s32 func_800F0E0C(s32, s32);
void func_800F559C(void);
s32 func_800FCA9C(void);
void func_800FCEB4(s32);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(f32 *, f32 *);
#endif
s32 func_8012EC28(f32 *);

void func_800FC810(void) {
    Ball *ball = &D_8016B248;
    f32 v[3];
    f32 *pos;
    s32 lvl;
    s16 t;

    switch (D_8015A6F0->unk48) {
    case 0xF:
    case 0x10:
    case 0x13:
    case 0x18:
        lvl = (s16)((s16)D_8015A6F0->unk4C / 50);
        if (lvl > 5) {
            lvl = 5;
        }
        if (func_8012E040(D_80145A00[lvl] * 10) && !(s8)func_800F0E0C(0x13, 5)) {
            if (ball->unk8 == D_8016B8E8->unk9E && (D_8016B8E8->unk82 & 1)) {
                func_800FCEB4(0x86);
            } else if (ball->unk8 == -1) {
                pos = ball->pos;
                v[0] = v[2] = 0.0f;
                v[1] = pos[1];
                if (func_8012EA74(v, pos) > D_8014F838 || !(ball->unk20 & 0x100)) {
                    t = D_8015A6F0->unk42;
                    if (t == func_8012EC28(pos) || (D_8016B8E8->unk82 & 1)) {
                        func_800FCEB4(0x85);
                    } else if (func_8012E040(0x1F4)) {
                        func_800FCEB4(0x21);
                    } else {
                        func_800FCEB4(0x22);
                    }
                } else if (D_8015A6F0->unk50 >= 0x3C) {
                    func_800FCEB4(0x87);
                }
            }
        }
        break;
    default:
        if (D_80159618->unk82 & 8) {
            if (D_80159618->unk82 & 1) {
                if (D_8016B8E8->unk82 & 1) {
                    func_800FCEB4(0x8B);
                } else if (D_8016B8E8->unk82 & 2) {
                    func_800FCEB4(0x21);
                } else {
                    func_800FCEB4(0x22);
                }
            }
        } else if (func_800FCA9C()) {
            func_800F559C();
        }
        break;
    }
}
