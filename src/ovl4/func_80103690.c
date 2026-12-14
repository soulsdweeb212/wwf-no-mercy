#include "common.h"

typedef struct SA {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    char pad10[0x14];
    s32 unk24;
    char pad28[0x1A];
    s16 unk42;
    char pad44[4];
    s32 unk48;
    char pad4C[8];
    s16 unk54;
} SA;
typedef struct SB {
    char pad0[0x80];
    u16 unk80;
    u16 unk82;
    char pad84[0x14];
    u16 unk98;
    char pad9A[0x4F];
    u8 unkE9;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_80159618;
extern u8 D_80162A80;
extern s32 D_8016B594;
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
extern f32 D_80159674;
extern f32 D_8015967C;
extern f32 D_8016B9C0;
extern f32 D_8016B9C8;
#endif
extern f64 D_801500C0;
extern f64 D_801500C8;
extern f64 D_801500D0;
extern f64 D_801500D8;
extern u16 D_8014D218[];
f32 func_8012E0F0(f32);
s32 func_800FD934(void);
void func_800FCEB4(s32);

void func_80103690(void) {
    f32 *p;
    f32 *q;
    f64 lim;
    s32 t;
    s32 k;
    s32 v;
    u16 u;

    if (D_8015A6F0->unk0 == 0x25) {
        if (!(D_8016B8E8->unk82 & 1) || !(D_80159618->unk82 & 4)) {
            func_800FCEB4(0);
            return;
        }
        if ((D_8016B8E8->unkE9 & 0x10) && (D_80162A80 & 1) && D_8016B594 < 4) {
            func_800FCEB4(0);
            return;
        }
    } else if (!(D_8016B8E8->unk82 & 1)) {
        func_800FCEB4(0);
        return;
    }
    lim = D_801500C0;
    if (lim < func_8012E0F0(D_8016B9C0) && lim < func_8012E0F0(D_8016B9C8)) {
        func_800FCEB4(0);
        return;
    }
    if (D_8016B9C8 > D_801500C8) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8015A6F0->unk24 != 1) {
            break;
        }
        D_8015A6F0->unkC = func_800FD934();
        t = D_8016B8E8->unk98;
        if (t & 0xF00) {
            if (D_8014D218[D_8015A6F0->unk54] & t) {
                D_8015A6F0->unk4++;
                return;
            }
            break;
        }
        return;
    case 1:
        if (D_8015A6F0->unk24 != 1) {
            break;
        }
        k = D_8015A6F0->unk42;
        if (k != D_8015A6F0->unk54) {
            break;
        }
        if (D_8015A6F0->unk48 == 0x30) {
            break;
        }
        switch (k) {
        case 0:
        case 2:
            p = &D_80159674;
            q = &D_8016B9C0;
            if (func_8012E0F0(*p - *q) < D_801500D0) {
                D_8015A6F0->unk4++;
                return;
            }
            if (*p > *q) {
                D_8015A6F0->unkC = 0x200;
                return;
            }
            D_8015A6F0->unkC = 0x100;
            return;
        case 1:
        case 3:
            p = &D_8015967C;
            q = &D_8016B9C8;
            if (func_8012E0F0(*p - *q) < D_801500D8) {
                D_8015A6F0->unk4++;
                return;
            }
            if (*p > *q) {
                D_8015A6F0->unkC = 0x400;
                return;
            }
            D_8015A6F0->unkC = 0x800;
            return;
        }
        return;
    case 2:
        v = D_8015A6F0->unk24;
        switch (v) {
        case 1:
            if (!(D_80159618->unk80 & 1)) {
                u = D_8014D218[D_8015A6F0->unk54];
                D_8015A6F0->unkE = 0x8000;
                D_8015A6F0->unkC = u;
            }
            return;
        case 0x1A:
            D_8015A6F0->unk4 = 3;
            return;
        }
        break;
    case 3:
        if (D_8015A6F0->unk24 == 0x1A) {
            return;
        }
        break;
    default:
        return;
    }
    func_800FCEB4(0);
}
