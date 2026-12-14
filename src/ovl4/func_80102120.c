#include "common.h"

typedef struct { u8 p0[0x38]; u32 unk38; } Sub;
typedef struct Obj_80102120 {
    u8 p0[0x14]; s32 unk14;
    u8 p18[0x82 - 0x18]; u16 unk82;
    u8 p84[0x94 - 0x84]; u16 unk94;
    u8 p96[0x9E - 0x96]; s16 unk9E; s16 unkA0;
    u8 pA2[0xF1 - 0xA2]; u8 unkF1;
    u8 pF2[0x2E4 - 0xF2]; SLOT_OF(Sub) unk2E4;
} Obj;
extern s32 D_80097EC0;
extern Obj *D_80159618;
extern Obj *D_8016B8E8;
extern Obj *D_8016B8EC;
extern Obj *D_8016B92C;
extern s32 func_801022F0();

s32 func_80102120(Obj *p, s32 arg1, Obj *a2, s32 a3) {
    s32 i;
    s32 t;
    s32 n;

    if (!(D_80097EC0 & 0x1000)) {
        if (D_8016B8E8->unk94 & 1) {
            return 0;
        }
        if (D_80097EC0 & 0x2000) {
            if (!(D_8016B92C->unk82 & 1)) {
                return 0;
            }
            if (D_8016B92C->unk14 != 1) {
                return 0;
            }
            if (D_8016B8E8->unk82 & 1) {
                if (!(SLOT_PTR(Sub, D_8016B92C->unk2E4)->unk38 & 0x500000)) {
                    return 0;
                }
            }
            if (D_8016B8E8->unk82 & 4) {
                if (!(SLOT_PTR(Sub, D_8016B92C->unk2E4)->unk38 & 0x200000)) {
                    return 0;
                }
            }
        }
        i = 0;
        if (D_80097EC0 & 0xC000) {
            n = -1;
            a2 = D_8016B8E8;
            p = D_8016B8EC;
            a3 = p->unkA0;
            for (; i < 4; i++) {
                if (a3 == n) continue;
                if (p->unk9E == a2->unk9E) continue;
                if (p->unk9E == D_80159618->unk9E) continue;
                t = p->unk14;
                if (t == 0xA3) continue;
                if (p->unkF1 & 1) continue;
                if (t != 1) continue;
                if (!(p->unk82 & 1)) continue;
                if ((a2->unk82 & 1) && (SLOT_PTR(Sub, p->unk2E4)->unk38 & 0x500000)) break;
                if (!(a2->unk82 & 4)) continue;
                if (SLOT_PTR(Sub, p->unk2E4)->unk38 & 0x200000) break;
            }
            if (i == 4) {
                return 0;
            }
        }
        if (func_801022F0(2, i, a2, a3)) {
            return 1;
        }
    }
    return 0;
}
