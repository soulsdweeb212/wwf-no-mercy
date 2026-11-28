#include "common.h"

typedef struct SA {
    char pad0[0x20];
    s32 unk20;
    char pad24[0x1A];
    s16 unk3E;
    char pad40[0x20];
    f32 unk60;
    char pad64[0x2C];
    f32 unk90;
} SA;
typedef struct SB {
    char pad0[0x14];
    s32 unk14;
    char pad18[0xD6];
    u8 unkEE;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_80159618;
extern f64 D_8014F778;
extern f64 D_8014F780;
extern f64 D_8014F788;
extern f64 D_8014F790;
extern s8 D_8016B590;
extern s8 D_8016B93C;
extern s8 D_80159980;
extern s32 D_80145958;
extern s16 D_8014596C[];
extern u16 D_80145978[];
extern s16 D_80145984[];
extern f32 D_8014598C[];
s32 func_8012E040(s32);
s8 func_800F0E0C(s32, s32);
void func_800FCEB4(s32);
void func_800FCFA4(s32 *);

static inline void inl(s16 pct, s16 sc) {
    s32 id;
    s32 x;

    if (D_80159618->unk14 == 0xCF && func_8012E040(pct)) {
        if (func_8012E040(sc)) {
            func_800FCEB4(0x83);
            return;
        }
        func_800FCFA4(&D_80145958);
        return;
    }
    id = D_80159618->unk14;
    if (id == 0xC4) {
        func_800FCEB4(0x7B);
        return;
    }
    if (D_8015A6F0->unk90 < D_8014F788) {
        if (id == 0xCC && func_8012E040(pct)) {
            if (func_8012E040(sc)) {
                func_800FCEB4(0x2F);
            } else {
                func_800FCEB4(7);
            }
            return;
        }
        if ((D_8016B8E8->unkEE & 4) && !func_800F0E0C(0x21, 5)) {
            func_800FCEB4(0x80);
            return;
        }
        if (func_8012E040(D_8014596C[D_80159980])) {
            func_800FCEB4(1);
            return;
        }
        if (D_8015A6F0->unk60 < D_8014F790
            && func_8012E040((s16)(0x3E8 - D_8014596C[D_80159980]))) {
            func_800FCEB4(6);
            return;
        }
        if (!(D_8015A6F0->unk3E < 0x33)) {
            func_800FCEB4(0x80);
            return;
        }
    }
    if (D_8016B8E8->unkEE & 4) {
        x = D_80145978[D_8016B93C] + 0x1F4;
    } else {
        x = D_80145978[D_8016B93C];
    }
    id = D_80159618->unk14;
    if (id != 0xC6) {
        if (id == 0xC4) {
            goto last;
        }
        if (!func_8012E040((s16)x)) {
            goto last;
        }
    }
    if (D_8015A6F0->unk3E < 0x33) {
        func_800FCEB4(0x7B);
        return;
    }
    if (func_800F0E0C(0x21, 5)) {
        func_800FCEB4(0x7B);
    } else {
        func_800FCEB4(0x80);
    }
    return;
last:
    func_800FCEB4(0x7B);
}

void func_800FB64C(void) {
    s32 pct;
    s32 pad[2];

    if ((D_8016B8E8->unkEE & 2) && D_80159618->unk14 == 0xC6) {
        func_800FCEB4(0x32);
        return;
    }
    if (D_8015A6F0->unk60 > D_8014F778) {
        if (!func_8012E040(D_8015A6F0->unk20)) {
            func_800FCEB4(0x30);
            return;
        }
        if ((D_8016B8E8->unkEE & 4) && D_80159618->unk14 != 0xC4) {
            func_800FCEB4(0x79);
            return;
        }
        if (func_8012E040(0x1F4)) {
            func_800FCEB4(0xA);
        } else {
            func_800FCEB4(0x7A);
        }
        return;
    }
    if (!func_8012E040(D_8015A6F0->unk20)) {
        return;
    }
    if (!(D_8015A6F0->unk60 < D_8014F780)) {
        func_800FCEB4(0x30);
        return;
    }
    pct = D_80145984[D_8016B590];
    inl(pct, pct * D_8014598C[D_8016B93C]);
}
