#include "common.h"

typedef struct { f32 a; f32 b; } Pair8;
typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0xE];
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    char pad64[4];
    f32 unk68;
    char pad6C[0x20];
    SLOT_OF(Pair8) unk8C;
    char pad90[0x10];
    f32 unkA0;
} StateA6F0;
typedef struct { s16 a; s16 b; u16 c; } E6;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
} SB8E8;
extern StateA6F0 *D_8015A6F0;
extern SB8E8 *D_8016B8E8;
extern E6 D_80145F20[];
extern u16 D_8014D220[];
extern f64 D_80150568;
extern f64 D_80150570;
extern f32 D_80159674;
extern f32 D_8016B9C0;
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(f32 *, f32 *);
#endif
void func_800FCEB4(s32);

void func_8010A1D0(void) {
    StateA6F0 *p = D_8015A6F0;
    E6 *e;
    s32 i;

    switch (p->unk4) {
    case 0:
        p->unkA0 = 0.0f;
        if (p->unk0 == 0x6D) {
            p->unkA0 = 160.0f;
            p->unk10 = 0x8000;
        } else {
            for (e = D_80145F20, i = 0; i < 4; i++, e++) {
                if (e->a == p->unk0) {
                    p->unkA0 = SLOT_PTR(Pair8, p->unk8C)[e->b].a;
                    p->unk10 = e->c;
                    break;
                }
            }
        }
        {
            StateA6F0 *q = D_8015A6F0;
            s32 v = q->unk0;
            if (v >= 0x69) {
                if (v < 0x6B) {
                    q->unkC = 4;
                    q->unk4 = 3;
                } else if (v < 0x6E) {
                    if (D_8016B8E8->unk14 != 3) {
                        s32 r = func_8012E1E4(&D_80159674, &D_8016B9C0);
                        D_8015A6F0->unkC = D_8014D220[r / 2] | 4;
                        D_8015A6F0->unk4 = 1;
                        break;
                    }
                    q->unk4 = 3;
                }
            }
        }
        break;
    case 1:
        switch (p->unk24) {
        case 2:
            break;
        case 4:
            p->unk4 = 2;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 2:
        switch (p->unk24) {
        case 2:
            p->unk4 = 3;
            break;
        case 4:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 3:
        switch (p->unk24) {
        case 2:
            if (D_8016B8E8->unk18 == 2) {
                if (D_8015A6F0->unk60 < D_80150568 && func_8012E040(D_8015A6F0->unk20)) {
                    StateA6F0 *q = D_8015A6F0;
                    switch (q->unk48) {
                    case 8:
                    case 0xB:
                        q->unkC = 0x20;
                        return;
                    }
                }
                {
                    StateA6F0 *q = D_8015A6F0;
                    if (q->unkA0 + D_80150570 > q->unk68) {
                        q->unkC = q->unk10;
                    }
                }
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 5: case 8: case 11:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
