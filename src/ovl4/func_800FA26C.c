#include "common.h"

typedef struct {
    char pad0[0xC];
    u16 unkC;
    char padE[0x3A];
    s32 unk48;
    char pad4C[0x1C];
    f32 unk68;
    char pad6C[0x14];
    u8 unk80;
    char pad81[3];
    u16 unk84;
} Pl;
typedef struct {
    char pad0[0x9E];
    s16 unk9E;
    char padA0[0x4E];
    u8 unkEE;
    u8 unkEF;
} En;
extern f64 D_8014F2F8, D_8014F300;
extern En *D_80159618;
extern Pl *D_8015A6F0;
extern s32 D_8016B580[];
extern En *D_8016B8E8;
s32 func_800F6524(void);
s32 func_800F66B8(void);
s32 func_800FAB0C(void);
void func_800FCEB4(s32);
s32 func_800FD694(En *, En *);

s32 func_800FA26C(void) {
    s32 a;
    s32 r;
    u8 x;
    u16 v;

    if (D_8016B8E8->unkEF & 1) {
        D_8015A6F0->unkC = 0x10;
    }
    if (D_8015A6F0->unk48 == 0x13) {
        a = 0x37;
        if (D_8015A6F0->unk68 > D_8014F2F8) {
            a = 0x30;
            goto L30;
        }
        goto hit;
    }
    x = D_8016B8E8->unkEE;
    if (x & 2) {
        a = 0x32;
        goto hit;
    }
    if (D_8016B580[D_8016B8E8->unk9E] == 0) {
        return 0;
    }
    if ((D_8015A6F0->unk84 & 8) && !(x & 4)) {
        return 0;
    }
    switch (D_8016B580[D_8016B8E8->unk9E]) {
    case 0x113:
        if (!(D_8016B8E8->unkEE & 4)) {
            return 0;
        }
    case 0x111:
        return func_800FAB0C() != 0;
    case 0x101:
        if (!(D_8016B8E8->unkEE & 4)) {
            return 0;
        }
    case 0x100:
        return func_800F6524() != 0;
    case 0x69:
        a = 5;
        goto hit;
    }
    if (D_8015A6F0->unk68 > D_8014F300) {
    L30:
        a = 0x30;
        goto hit;
    }
    v = D_8015A6F0->unk84;
    if (v & 0x1000) {
        if (D_8015A6F0->unk80 & 0x10) {
            if (!func_800FD694(D_8016B8E8, D_80159618)) {
            L64:
                a = 0x64;
                goto hit;
            }
            if (D_8015A6F0->unk84 & 0x4000) {
                a = 2;
            } else {
                a = 1;
            }
            goto hit;
        }
        switch (D_8016B580[D_8016B8E8->unk9E]) {
        case 0x68:
            a = 4;
            goto hit;
        case 0xC0:
            a = 0xB;
            goto hit;
        case 0xC2:
            a = 0xC;
            goto hit;
        case 0xC4:
            a = 0xD;
            goto hit;
        case 0xC6:
            a = 0xE;
            goto hit;
        case 0x116:
            if (func_800F66B8()) {
                return 1;
            }
            break;
        }
        return 0;
    }
    if (v & 0x2000) {
        if (!(D_8015A6F0->unk80 & 0x10)) {
            return 0;
        }
        r = func_800FD694(D_8016B8E8, D_80159618);
        a = 1;
        if (!r) {
            a = 0x64;
            goto L64;
        }
        goto hit;
    }
    if (v & 0x100) {
        if (!(v & 0x10)) {
            r = func_800FD694(D_8016B8E8, D_80159618);
            a = 0x64;
            if (!r) {
                goto hit;
            }
            r = D_8015A6F0->unk84 & 0x4000;
            a = 2;
            if (!r) {
                goto one;
            }
            goto hit;
        }
        a = 2;
        if (v & 0x4000) {
            goto hit;
        }
    one:
        a = 1;
        goto hit;
    }
    if (!(v & 0x200)) {
        return 0;
    }
    a = 9;
hit:
    func_800FCEB4(a);
    return 1;
}
