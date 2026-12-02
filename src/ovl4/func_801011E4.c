#include "common.h"

typedef struct SA {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[2];
    s8 unk14;
    char pad15[0x6B];
    u8 unk80;
    char pad81;
    u16 unk82;
    u16 unk84;
} SA;
typedef struct SB {
    char pad0[0x78];
    s32 unk78;
    char pad7C[0x22];
    s16 unk9E;
    char padA0[0x4E];
    u8 unkEE;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern u16 D_8014D218[];
extern u16 D_8014D228[];
extern s32 D_8016B580[];
s32 func_80101BDC(void);
s32 func_8012DFF4(void);
void func_800FCEB4(s32);

s32 func_801011E4(void) {
    SA *a;
    SA *p;
    SB *b;
    SB *b2;
    s32 w;
    s32 w2;
    s32 k;
    u16 fl;
    u16 t;

    if (D_8016B8E8->unk78 & 0x600) {
        return 0;
    }
    if ((D_8015A6F0->unk84 & 8) && !(D_8016B8E8->unkEE & 4)) {
        return 0;
    }
    a = D_8015A6F0;
    if (!(a->unk82 & 1)) {
        return 0;
    }
    fl = a->unk84;
    if (fl & 0x1000) {
        b2 = D_8016B8E8;
        w2 = b2->unk78;
        if (w2 & 0x180) {
            return 0;
        }
        if (!(a->unk80 & 0x10)) {
            return 0;
        }
        if (fl & 8) {
            if (!(b2->unkEE & 4)) {
                return 0;
            }
            k = func_80101BDC();
            p = D_8015A6F0;
            t = D_8014D218[k];
            p->unk10 = t | 4;
            p->unk4++;
            return 1;
        }
        if (fl & 0x4000) {
            if (!(w2 & 4)) {
                return 0;
            }
        } else if (w2 & 4) {
            return 0;
        }
        if (!(D_8015A6F0->unk84 & 0xC00)) {
            D_8015A6F0->unk10 = D_8014D218[func_80101BDC()] | 4;
            D_8015A6F0->unk4++;
        } else {
            func_800FCEB4(0x78);
        }
        return 1;
    }
    if (fl & 0x2000) {
        b = D_8016B8E8;
        w = b->unk78;
        if (w & 0x100) {
            if (!(fl & 8)) {
                func_800FCEB4(0x1A);
                return 1;
            }
            if ((w & 5) != 5) {
                return 0;
            }
            if (w & 0x80) {
                if (D_8016B580[b->unk9E] != 0x8A) {
                    return 0;
                }
                a->unk14 = 0x50;
                D_8015A6F0->unk4++;
                return 1;
            }
            if (D_8016B580[b->unk9E] != 0x80) {
                return 0;
            }
            a->unk14 = 0x50;
            D_8015A6F0->unk4++;
            return 1;
        }
        if (w & 0x684) {
            return 0;
        }
        if (!(a->unk80 & 0x10)) {
            return 0;
        }
        k = func_8012DFF4() % 4;
        p = D_8015A6F0;
        t = D_8014D228[k];
        p->unk10 = t | 4;
        p->unk4++;
        return 1;
    }
    if (fl & 8) {
        b = D_8016B8E8;
        w = b->unk78;
        if ((w & 0x105) != 5) {
            return 0;
        }
        if (fl & 0x10) {
            if (w & 0x80) {
                if (D_8016B580[b->unk9E] != 0x51) {
                    return 0;
                }
                a->unk14 = 0x50;
                D_8015A6F0->unk4++;
                return 1;
            }
        } else if (!(w & 0x80)) {
            if (D_8016B580[b->unk9E] != 0x46) {
                return 0;
            }
            a->unk14 = 0x50;
            D_8015A6F0->unk4++;
            return 1;
        }
        a->unkE = 0x20;
        a->unkC = 0x20;
        a->unk4 = 3;
        return 1;
    }
    if (fl & 0x4000) {
        if (!(D_8016B8E8->unk78 & 4)) {
            return 0;
        }
    } else if (D_8016B8E8->unk78 & 4) {
        return 0;
    }
    if (D_8015A6F0->unk84 & 0x10) {
        if (D_8016B8E8->unk78 & 0x80) {
            func_800FCEB4(0x1A);
            return 1;
        }
        D_8015A6F0->unkE = 0x20;
        D_8015A6F0->unkC = 0x20;
        D_8015A6F0->unk4 = 3;
        return 1;
    }
    if (D_8016B8E8->unk78 & 0x80) {
        return 0;
    }
    func_800FCEB4(0x1A);
    return 1;
}
