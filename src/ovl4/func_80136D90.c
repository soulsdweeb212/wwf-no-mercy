#include "common.h"

typedef struct S {
    char pad0[0x3C];
    u16 unk3C;
} S;
typedef struct W {
    char pad0[0x80];
    u16 unk80;
    char pad82[0x1A];
    u16 unk9C;
    s16 unk9E;
    char padA0[0x4B];
    u8 unkEB;
    char padEC[2];
    u8 unkEE;
    char padEF[0x1F5];
    SLOT_OF(S) unk2E4;
} W;
extern s16 D_8014DC90[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(W *, s32, s32);
#endif

s32 func_80136D90(W *arg0, W *arg1) {
    s32 flags;
    s32 alt;
    s32 idx;
    s32 bit;
    s32 anim;
    s32 sel;
    s32 frame;

    flags = arg0->unkEB;
    alt = arg1->unk80 & 0x10;
    idx = (flags & 1) * 4;
    if (alt) {
        idx += 2;
    }
    bit = flags & 2;
    idx += bit != 0;
    sel = D_8014DC90[idx];
    anim = sel;
    if (arg0->unkEE & 4) {
        if (!alt) {
            switch (sel) {
                case 0xEC:
                    if (SLOT_PTR(S, arg0->unk2E4)->unk3C & 0x1000) {
                        anim = 0x9B;
                    }
                    break;
                case 0xEE:
                    if (SLOT_PTR(S, arg0->unk2E4)->unk3C & 0x2000) {
                        anim = 0x9C;
                    }
                    break;
                case 0xF0:
                    if (SLOT_PTR(S, arg0->unk2E4)->unk3C & 0x4000) {
                        anim = 0x9D;
                    }
                    break;
                case 0xF2:
                    if (SLOT_PTR(S, arg0->unk2E4)->unk3C & 0x8000) {
                        anim = 0x9E;
                    }
                    break;
            }
        }
    }
    if (arg0->unkEB & 0x10) {
        anim = sel;
        switch (sel) {
            case 0xEC:
                if (SLOT_PTR(S, arg1->unk2E4)->unk3C & 0x1000) {
                    anim = 0x9B;
                }
                break;
            case 0xEE:
                if (SLOT_PTR(S, arg1->unk2E4)->unk3C & 0x2000) {
                    anim = 0x9C;
                }
                break;
            case 0xF0:
                if (SLOT_PTR(S, arg1->unk2E4)->unk3C & 0x4000) {
                    anim = 0x9D;
                }
                break;
            case 0xF2:
                if (SLOT_PTR(S, arg1->unk2E4)->unk3C & 0x8000) {
                    anim = 0x9E;
                }
                break;
        }
        frame = arg1->unk9E;
    } else {
        frame = arg0->unk9E;
    }
    func_800EC698(arg0, frame, anim);
    if ((arg0->unkEB & 8) || (arg1->unk9C & 0x10)) {
        func_800EC698(arg1, arg1->unk9E, sel + 1);
        return 1;
    }
    return 0;
}
