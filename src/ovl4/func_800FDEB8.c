#include "common.h"

typedef struct W { char pad[0x38]; u32 unk38; } W;
typedef struct Z {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    char padE[2];
    u16 unk10;
    char pad12[6];
    s32 unk18;
    char pad1C[4];
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    char pad64[4];
    f32 unk68;
    char pad6C[0x14];
    u16 unk80;
    char pad82[4];
    u16 unk86;
    char pad88[0x10];
    u16 unk98;
    char pad9A[2];
    s32 unk9C;
    char padA0[0x244];
    SLOT_OF(W) unk2E4;
} Z;
extern Z *D_8015A6F0, *D_8016B8E8, *D_80159618;
#ifdef TARGET_PC
/* PC: these names are inside the objects at D_80159674 and D_8016B9C0. Variables of their own would be other
 * memory, and the compiler takes two names for two objects, so the PC goes through those objects. */
extern f32 D_80159674[3];
extern f32 D_8016B9C0[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_80159674, D_8015967C, D_8016B9C0, D_8016B9C8;
#endif
extern u16 D_80145C54[], D_80145C5C[], D_8014D218[];
extern s32 D_80145C64[];
extern const f64 D_8014FC80, D_8014FC88, D_8014FC90, D_8014FC98;
void func_800FCEB4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
f32 func_800FD5FC(s32, void *);
#endif
s32 func_800FD694(Z *, Z *);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
f32 func_8012E0F0(f32);
s32 func_8012E1B4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(void *, void *);
#endif

void func_800FDEB8(void) {
    s32 v, r;
    f64 k;
    f32 d;
    Z *s;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (!(SLOT_PTR(W, D_8016B8E8->unk2E4)->unk38 & 0x1800000)) break;
        if (D_8015A6F0->unk48 == 0xF) break;
        v = func_8012E1B4(func_8012EA9C(&D_8016B9C0, &D_80159674));
        D_8015A6F0->unk9C = v;
        k = D_8014FC80;
        if (k < func_800FD5FC(v, &D_8016B9C0)) {
            D_8015A6F0->unk18 = 0;
            D_8015A6F0->unk4 = 2;
            return;
        }
        D_8015A6F0->unk18 = 0xF;
        if (k < func_800FD5FC(D_80145C64[D_8015A6F0->unk9C], &D_8016B9C0)) {
            D_8015A6F0->unk10 = D_80145C54[D_8015A6F0->unk9C];
            if (D_8016B8E8->unk98 & D_8015A6F0->unk10) {
                D_8015A6F0->unk18 = 0x2D;
                D_8015A6F0->unk10 = D_80145C54[D_8015A6F0->unk9C ^ 2];
            }
        } else {
            D_8015A6F0->unk10 = D_80145C5C[D_8015A6F0->unk9C];
            if (D_8016B8E8->unk98 & D_8015A6F0->unk10) {
                D_8015A6F0->unk18 = 0x2D;
                D_8015A6F0->unk10 = D_80145C54[D_8015A6F0->unk9C ^ 2];
            }
        }
        D_8015A6F0->unk4 = 1;
        return;
    case 1:
        if (D_8015A6F0->unk24 != 1) break;
        if (--D_8015A6F0->unk18 > 0) {
            D_8015A6F0->unkC = D_8015A6F0->unk10;
        } else {
            D_8015A6F0->unk4 = 0;
        }
        return;
    case 2:
        if (D_8015A6F0->unk24 != 1) break;
        switch (D_8015A6F0->unk9C) {
        case 0:
        case 2:
            if (D_80159674 > D_8016B9C0) {
                D_8015A6F0->unk10 = 0x200;
            } else {
                D_8015A6F0->unk10 = 0x100;
            }
            break;
        case 1:
        case 3:
            if (D_8015967C > D_8016B9C8) {
                D_8015A6F0->unk10 = 0x400;
            } else {
                D_8015A6F0->unk10 = 0x800;
            }
            break;
        }
        D_8015A6F0->unk4++;
        return;
    case 3:
        if (D_8015A6F0->unk24 != 1) break;
        switch (D_8015A6F0->unk9C) {
        case 0:
        case 2:
            d = func_8012E0F0(D_80159674 - D_8016B9C0);
            break;
        case 1:
        default:
            d = func_8012E0F0(D_8015967C - D_8016B9C8);
            break;
        }
        if (d < D_8014FC88) {
            D_8015A6F0->unk4++;
            return;
        }
        D_8015A6F0->unkC = D_8015A6F0->unk10;
        return;
    case 4:
        if (D_8015A6F0->unk48 == 0xF) break;
        D_8015A6F0->unk86 = 0;
        if (func_800FD694(D_8016B8E8, D_80159618)) {
            s = D_8015A6F0;
            if (s->unk0 == 4) {
                s->unkC = D_8014D218[s->unk9C] | 4;
                s->unk4++;
                return;
            }
        } else {
            s = D_8015A6F0;
            if (s->unk0 == 5) {
                s->unkC = D_8014D218[s->unk9C] | 4;
                s->unk4++;
                return;
            }
        }
        D_8015A6F0->unk86 = D_8015A6F0->unk0;
        func_800FCEB4(0x64);
        return;
    case 5:
        if (D_8015A6F0->unk24 == 2) return;
        if (D_8015A6F0->unk24 == 4) {
            D_8015A6F0->unk4++;
            return;
        }
        func_800FCEB4(0);
        return;
    case 6:
        if (D_8015A6F0->unk24 == 2) {
            D_8015A6F0->unk4++;
            return;
        }
        if (D_8015A6F0->unk24 == 4) return;
        break;
    case 7:
        switch (D_8015A6F0->unk24) {
        case 2:
            if (D_8016B8E8->unk18 != 2) return;
            if (D_8015A6F0->unk60 < D_8014FC90 && func_8012E040(D_8015A6F0->unk20) != 0) {
                switch (D_8015A6F0->unk48) {
                case 8:
                case 0xB:
                    D_8015A6F0->unkC = 0x20;
                    return;
                }
            }
            if (D_8015A6F0->unk68 < D_8014FC98) {
                if ((D_80159618->unk80 & 3) || D_8015A6F0->unk48 == 0xF) {
                    if (func_8012E040(D_8015A6F0->unk20) == 0) {
                        func_800FCEB4(0x77);
                        return;
                    }
                    r = func_8012DFF4();
                    if (r < 200) {
                        D_8015A6F0->unkC = 0x10;
                        return;
                    }
                    if (r < 0x258) {
                        D_8015A6F0->unkC = 0x20;
                        return;
                    }
                    func_800FCEB4(0x77);
                    return;
                }
                D_8015A6F0->unkC = 0x8000;
            }
            return;
        case 4:
            func_800FCEB4(0x77);
            return;
        case 5:
        case 0xB:
            return;
        }
        break;
    default:
        return;
    }
    func_800FCEB4(0);
}
