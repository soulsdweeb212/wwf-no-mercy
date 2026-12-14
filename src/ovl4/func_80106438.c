#include "common.h"

typedef struct Ctl {
    s32 unk0;
    s32 state;
    s32 unk8;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    char pad15[0xF];
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[8];
    s16 unk54;
} Ctl;
typedef struct Wr {
    char pad0[0x82];
    u16 unk82;
} Wr;
extern Ctl *D_8015A6F0;
extern Wr *D_80159618;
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
extern u16 D_8014D220[];
extern const f64 D_80150210, D_80150218, D_80150220, D_80150228, D_80150230, D_80150238, D_80150240, D_80150248;
void func_800FCEB4(s32);
f32 func_8012E0F0(f32);

void func_80106438(void) {
    f32 d;
    Ctl *p;
    switch (D_8015A6F0->state) {
    case 0:
        if (!(D_80159618->unk82 & 4) || D_8015A6F0->unk48 == 0x30) {
            func_800FCEB4(0);
            return;
        }
        switch (D_8015A6F0->unk54) {
        case 0: case 2:
            d = D_80159674 - D_8016B9C0;
            if (D_80150210 <= d) D_8015A6F0->unkC = 0x200;
            if (d <= D_80150218) D_8015A6F0->unkC = 0x100;
            if (func_8012E0F0(d) < D_80150210) D_8015A6F0->state++;
            return;
        case 1: case 3:
            d = D_8015967C - D_8016B9C8;
            if (D_80150220 <= d) D_8015A6F0->unkC = 0x400;
            if (d <= D_80150228) D_8015A6F0->unkC = 0x800;
            if (func_8012E0F0(d) < D_80150220) D_8015A6F0->state++;
            return;
        }
        return;
    case 1:
        if (!(D_80159618->unk82 & 4)) {
            func_800FCEB4(0);
            return;
        }
        p = D_8015A6F0;
        if (p->unk48 == 0x30) {
            func_800FCEB4(0);
            return;
        }
        switch (p->unk54) {
        case 0:
            if (D_8015967C < D_80150230) { p->unkC = 0x800; return; }
            break;
        case 1:
            if (D_80159674 < D_80150238) { p->unkC = 0x100; return; }
            break;
        case 2:
            if (D_8015967C > D_80150240) { p->unkC = 0x400; return; }
            break;
        case 3:
            if (D_80159674 > D_80150248) { p->unkC = 0x200; return; }
            break;
        default:
            return;
        }
        p->state++;
        return;
    case 2:
        D_8015A6F0->unkC = D_8014D220[D_8015A6F0->unk54] | 4;
        if (D_8015A6F0->unk0 == 0x3F) {
            D_8015A6F0->unk10 = 0x8000;
            D_8015A6F0->unk14 = 0;
        }
        if (D_8015A6F0->unk0 == 0x40) {
            D_8015A6F0->unk10 = 0;
            D_8015A6F0->unk14 = 0x50;
        }
        D_8015A6F0->state++;
        return;
    case 3:
        if (D_8015A6F0->unk24 == 2) return;
        if (D_8015A6F0->unk24 == 4) {
            D_8015A6F0->state++;
            return;
        }
        func_800FCEB4(0);
        return;
    case 4:
        switch (D_8015A6F0->unk24) {
        case 2:
            if (!(D_80159618->unk82 & 4) || D_8015A6F0->unk48 == 0x30) {
                D_8015A6F0->unkE = 0xF00;
                return;
            }
        case 4:
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            D_8015A6F0->unk13 = D_8015A6F0->unk14;
            return;
        case 0x1A:
            return;
        }
        func_800FCEB4(0);
        return;
    case 5:
        if (D_8015A6F0->unk24 == 0x1A) {
            D_8015A6F0->unk12 = 0;
            D_8015A6F0->unk13 = 0x50;
            return;
        }
        if (D_8015A6F0->unk24 == 0x2B) return;
        func_800FCEB4(0);
        return;
    case 6:
        if (D_8015A6F0->unk24 == 0x1A) return;
        func_800FCEB4(0);
    }
}
