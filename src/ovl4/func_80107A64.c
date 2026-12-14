#include "common.h"

typedef struct S6F0 {
    s32 unk0;
    s32 state;
    char pad8[4];
    u16 unkC;
    u16 unkE;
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
    char pad6C[0x10];
    f32 unk7C;
    u8 unk80;
    char pad81;
    u16 unk82;
    char pad84[2];
    u16 unk86;
} S6F0;

typedef struct Q358 {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x80];
    u16 unk98;
} Q358;

typedef struct R618 {
    char pad0[0x80];
    u16 unk80;
    char pad82[8];
    u16 unk8A;
} R618;

extern S6F0 *D_8015A6F0;
extern Q358 *D_8016B8E8;
extern R618 *D_80159618;
extern s32 D_8016B9C0;
extern f32 D_80159674[];
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern s32 D_8014D238[];
extern u16 D_8014D258[];
extern const f64 D_80150470, D_80150478;
void func_800FCEB4(s32);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
s32 func_8012E1CC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(void *, f32 *);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C and func_8012ED34 */
f32 func_8012ED0C(f32, f32);
s32 func_8012ED34(f32, f32);
#endif

void func_80107A64(void)
{
    s32 s1;
    s32 d;
    s32 v;
    u16 m;

    switch (D_8015A6F0->state) {
    case 0:
        D_8015A6F0->unk86 = 0;
        switch (D_8015A6F0->unk0) {
        case 0x4D:
            D_8015A6F0->state = 4;
            break;
        case 0x4E:
        case 0x50:
            if (D_80159618->unk8A & 1) {
                D_8015A6F0->unkC = 2;
                D_8015A6F0->state++;
            } else {
                D_8015A6F0->state = 3;
            }
            break;
        case 0x4F:
        case 0x51:
            if (D_80159618->unk8A & 1) {
                D_8015A6F0->state = 3;
            } else {
                D_8015A6F0->unkC = 2;
                D_8015A6F0->state++;
            }
            break;
        }
        break;
    case 1:
        if (D_8015A6F0->unk24 == 0x35) {
            D_8015A6F0->state++;
        } else {
            func_800FCEB4(0);
        }
        break;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 1:
            D_8015A6F0->state++;
            break;
        case 0x2F:
        case 0x35:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 3:
        m = D_80159618->unk80;
        if (!(m & 8)) {
            func_800FCEB4(0);
            break;
        }
        v = D_8015A6F0->unk0;
        if (v < 0x4E) break;
        if (v < 0x50) {
            D_8015A6F0->state++;
            break;
        }
        if (v >= 0x52) break;
        if (!(m & 0x10)) {
            D_8015A6F0->unk86 = v;
            func_800FCEB4(0x14);
            break;
        }
        D_8015A6F0->state++;
        break;
    case 4:
        s1 = func_8012E1E4(&D_8016B9C0, D_80159674);
        if (func_8012ED0C(D_80159674[0], D_8015967C) > D_80150470) {
            if (func_8012E0DC(func_8012E294(D_8014D238[func_8012E1CC(func_8012ED34(D_80159674[0], D_8015967C))], D_8014D238[s1])) < 0x300) {
                if (func_8012E040(500)) {
                    d = 2;
                } else {
                    d = -2;
                }
                s1 = (s1 + d) & 7;
            }
        }
        D_8015A6F0->unk10 = D_8014D258[s1];
        D_8015A6F0->state++;
        break;
    case 5:
        if (D_8016B8E8->unk14 == 1) {
            if (D_8015A6F0->unk7C + D_80150478 < D_8015A6F0->unk68) {
                D_8015A6F0->state++;
            } else if (D_8016B8E8->unk98 == 0) {
                D_8015A6F0->unkC = D_8015A6F0->unk10;
            } else {
                func_800FCEB4(0);
            }
        } else {
            func_800FCEB4(0);
        }
        if (D_8015A6F0->unk48 != 0xF) {
            func_800FCEB4(0);
        }
        break;
    case 6:
        D_8015A6F0->unkC = 4;
        D_8015A6F0->state++;
        break;
    case 7:
        switch (D_8015A6F0->unk24) {
        case 2:
            if (D_8015A6F0->unk68 < D_8015A6F0->unk7C) {
                D_8015A6F0->unkE = 0x4000;
                D_8015A6F0->unkC = 0x4000;
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 0xA:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
