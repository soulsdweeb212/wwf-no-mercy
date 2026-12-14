#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    char padE[2];
    u16 unk10;
    char pad12[6];
    s32 unk18;
    char pad1C[0x2C];
    s32 unk48;
    char pad4C[0xA];
    s16 unk56;
    char pad58[8];
    f32 unk60;
    char pad64[0x1E];
    u16 unk82;
} StateA6F0;
typedef struct {
    char pad0[0xEF];
    u8 unkEF;
} SB8E8;
typedef struct {
    char pad0[0x14];
    s32 unk14;
} S9618;
extern StateA6F0 *D_8015A6F0;
extern S9618 *D_80159618;
extern SB8E8 *D_8016B8E8;
extern s32 D_8014D238[];
extern u16 D_8014D258[];
extern f64 D_801500F0;
extern f64 D_801500F8;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#else
extern f32 D_80159674;
extern f32 D_8015967C;
#endif
extern f32 D_8016B9C0;
extern s8 D_8016B9E0;
void func_800F2968(s32);
void func_800FCEB4(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
s32 func_8012E1CC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(f32 *, f32 *);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C and func_8012ED34 */
f32 func_8012ED0C(f32, f32);
s32 func_8012ED34(f32, f32);
#endif

void func_80104024(void) {
    StateA6F0 *p = D_8015A6F0;
    s32 r;
    s32 k;
    f32 *pos;

    switch (p->unk4) {
    case 0:
        pos = &D_80159674;
        r = func_8012E1E4(pos, &D_8016B9C0);
        if (func_8012ED0C(*pos, D_8015967C) > D_801500F0 &&
            func_8012E0DC(func_8012E294(D_8014D238[func_8012E1CC(func_8012ED34(*pos, D_8015967C))], D_8014D238[r])) < 0x300) {
            k = func_8012E040(0x1F4) ? 2 : -2;
            D_8015A6F0->unk10 = D_8014D258[(r + k) & 7];
            D_8015A6F0->unk18 = (func_8012DFF4() & 0x1F) + 5;
            D_8015A6F0->unk4++;
        } else {
            s32 t = func_8012DFF4();
            k = 0;
            if (t >= 0x190) {
                k = func_8012DFF4() % 5 + 2;
            }
            D_8015A6F0->unk10 = D_8014D258[(r + k) & 7];
            D_8015A6F0->unk18 = (func_8012DFF4() & 0x1F) + 7;
            D_8015A6F0->unk4++;
        }
        break;
    case 1: {
        s32 n = p->unk18 - 1;
        p->unkC = p->unk10;
        p->unk18 = n;
        if (n > 0 && p->unk56 == D_80159618->unk14) {
            switch (p->unk56) {
            case 1:
            case 0x1B:
            case 0x1C:
            case 0x2E:
                break;
            default:
                p = D_8015A6F0;
                if (p->unk60 > D_801500F8 && (p->unk82 & 0x101)) {
                    s32 a;
                    if ((D_8016B8E8->unkEF & 1) && D_8016B9E0 == 3) {
                        a = (p->unk48 != 0xF) ? 0x190 : 0;
                    } else {
                        a = 0x190;
                    }
                    if (func_8012E040(a)) {
                        func_800F2968(1);
                    }
                }
                break;
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    }
    }
}
