#include "common.h"

typedef struct Sub2E4 {
    u8 pad0[0x18];
    s8 unk18;
    u8 pad19[0x34 - 0x19];
    s32 unk34;
    s32 unk38;
    u16 unk3C;
} Sub2E4;
typedef struct Sub88 {
    u8 pad0[0x20];
    s32 unk20;
} Sub88;
typedef struct Actor {
    u8 pad0[0x80];
    u8 unk80;
    u8 pad81;
    u16 unk82;
    u16 pad84;
    u16 unk86;
    SLOT_OF(Sub88) unk88;
    u8 pad8C[0x9E - 0x8C];
    s16 unk9E;
    u8 padA0[0xEE - 0xA0];
    u8 unkEE;
    u8 padEF[0x2E4 - 0xEF];
    SLOT_OF(Sub2E4) unk2E4;
} Actor;
typedef struct Pair {
    s16 a;
    s16 b;
} Pair;

extern Pair D_80145D34[];
extern Pair D_80145D54[];
extern f64 D_8014FD68;
extern f64 D_8014FD70;
extern s32 D_80159674;
extern Actor *D_8015A6F0;
extern s32 D_8016B580[];
extern s8 D_8016B718[];
extern Actor *D_8016B8E8;
extern s32 D_8016B9C0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
f32 func_800FD5FC(s32, s32 *);
#endif
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(s32 *, s32 *);
#endif

s32 func_800FFE6C(s32 arg0) {
    s16 buf[8];
    s32 count;
    Pair *table;
    s32 n;
    s32 i;
    s32 ret;
    s16 idx;
    f32 f;

    if (D_8016B8E8->unkEE & 4) {
        idx = D_8016B8E8->unk9E;
        if (D_8016B718[idx]) {
            if (D_8016B580[idx] == 0x5E) {
                return 0x12;
            }
        } else if (SLOT_PTR(Sub2E4, D_8016B8E8->unk2E4)->unk3C & 4) {
            return 0x12;
        }
    }
    if (D_8015A6F0->unk82 & 1) {
        f = func_800FD5FC((func_8012E1E4(&D_80159674, &D_8016B9C0) / 2) ^ 2, &D_80159674);
        if (SLOT_PTR(Sub2E4, D_8016B8E8->unk2E4)->unk38 & 0x1800000) {
            if (f < D_8014FD68) {
                count = 8;
            } else {
                count = 3;
            }
        } else {
            if (f < D_8014FD70) {
                count = 7;
            } else {
                count = 3;
            }
        }
    } else {
        count = 3;
    }
    table = D_80145D34;
    if (arg0 == 1) {
        table = D_80145D54;
    }
    idx = D_8016B8E8->unk9E;
    if (D_8016B718[idx]) {
        for (i = 0; i < count; i++) {
            if (D_8016B580[idx] == table[i].a) {
                return table[i].b;
            }
        }
    }
    if (count == 8 && (D_8015A6F0->unk80 & 0x40) && func_8012E040(0x352)) {
        ret = func_8012E040(0x1F4);
        if (ret) {
            return 0x69;
        }
        return 0x6A;
    }
    if (func_8012E040(0x190)) {
        n = 0;
        for (i = 0; i < count; i++) {
            if (SLOT_PTR(Sub88, D_8015A6F0->unk88)[table[i].a].unk20 & 0x8000) {
                buf[n++] = table[i].b;
            }
        }
        if (n > 0) {
            ret = func_8012DFF4() % n;
            return buf[ret];
        }
    }
    ret = func_8012DFF4() % count;
    return table[ret].b;
}
