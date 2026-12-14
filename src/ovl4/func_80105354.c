#include "common.h"

#define F(p,t,o) (*(t *)((u8 *)(p) + (o)))
typedef struct Ctl {
    s32 unk0;
    s32 state;
    s32 unk8;
    u16 unkC;
    char padE[0x12];
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    s32 unk64;
    char pad68[0x1A];
    u16 unk82;
    char pad84[4];
    SLOT_OF(u8) unk88;
} Ctl;
typedef struct Wr {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    s16 unkA0;
    char padA2[0x6A];
    s32 unk10C;
    char pad110[0x10];
    u8 unk120[0xC];
    char pad12C[0x22C];
} Wr;
extern Ctl *D_8015A6F0;
extern Wr *D_8016B8E8, *D_80159618, *D_8016B720, *D_8016B8EC;
extern u32 D_80097EC0;
extern u8 D_80159674[];
extern const f64 D_80150148, D_80150190, D_80150198, D_801501A0;
void func_800F559C(void);
void func_800FCEB4(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif

void func_80105354(void) {
    s32 i, v, s0, a;
    Ctl *p = D_8015A6F0;
    Wr *w;
    Wr *e;

    switch (p->state) {
    case 0:
        w = D_8016B8E8;
        if (w->unk18 == 2) {
            if (p->unk60 < D_80150148) {
                if (p->unk82 & 0x101) {
                    p->unkC = 0x10;
                    if (func_8012E0DC(func_8012E294(w->unk10C, p->unk64)) >= 0xAA) return;
                    s0 = (F(SLOT_PTR(u8, D_8015A6F0->unk88), u32, 0x1EA4) & 0x8000) ? 0x320 : 0x1F4;
                    if (func_8012E040(D_8015A6F0->unk20)) {
                        switch (D_8015A6F0->unk48) {
                        case 11:
                            D_8015A6F0->unkC |= 0x4000;
                            func_800FCEB4(0);
                            break;
                        case 14:
                            D_8015A6F0->unkC |= 0x8000;
                            func_800FCEB4(0);
                            break;
                        case 15:
                            D_8015A6F0->state++;
                            break;
                        case 1:
                            a = func_8012E040(s0) ? 0x4000 : 0x8000;
                            D_8015A6F0->unkC |= a;
                            func_800FCEB4(0);
                            break;
                        case 8:
                            D_8015A6F0->unkC |= 0x20;
                            D_8015A6F0->state++;
                            break;
                        default:
                            v = D_80159618->unk80;
                            if (v & 0xC0) {
                                D_8015A6F0->state++;
                            } else if (v & 7) {
                                D_8015A6F0->state++;
                            }
                            break;
                        }
                    } else {
                        v = func_8012DFF4();
                        if (v < 0x1C2) {
                            a = func_8012E040(s0) ? 0x4000 : 0x8000;
                            D_8015A6F0->unkC |= a;
                            func_800FCEB4(0);
                        } else if (v < 0x384) {
                            D_8015A6F0->unkC |= 0x20;
                            D_8015A6F0->state++;
                        } else {
                            D_8015A6F0->unkC = 0;
                            D_8015A6F0->state++;
                        }
                    }
                }
            } else {
                if (D_80097EC0 & 0x2000) {
                    Wr *r = D_8016B720;
                    if (w->unk82 & r->unk82 & 1) {
                        if (func_8012EA74(D_80159674, r->unk120) < D_80150190) {
                            D_8015A6F0->unkC = 0x10;
                            func_800F559C();
                            return;
                        }
                    }
                }
                if (D_80097EC0 & 0xC000) {
                    e = D_8016B8EC;
                    for (i = 0; i < 4; i++, e++) {
                        if (e->unkA0 == -1) continue;
                        if (e->unk9E == D_8016B8E8->unk9E) continue;
                        if (e->unk9E == D_80159618->unk9E) continue;
                        if (func_8012EA74(D_80159674, e->unk120) < D_80150198) {
                            D_8015A6F0->unkC = 0x10;
                            func_800F559C();
                            return;
                        }
                    }
                }
                D_8015A6F0->state++;
                return;
            }
        } else if (w->unk18 < 2) {
            if (func_8012E040(p->unk20)) {
                if (D_8015A6F0->unk60 < D_801501A0) D_8015A6F0->unkC = 0x10;
            }
        } else {
            p->state = 1;
        }
        if (D_8015A6F0->unk24 == 0x18) return;
        break;
    case 1:
        switch (p->unk24) {
        case 0x18:
            return;
        case 1:
            if (func_8012E040(p->unk20)) {
                switch (D_8015A6F0->unk48) {
                case 8:
                    D_8015A6F0->unkC = 0x10;
                    return;
                case 0xB:
                    if (func_8012E040(0x1F4)) func_800FCEB4(0x2B);
                    else func_800FCEB4(0x2A);
                    return;
                }
            }
            break;
        }
        break;
    default:
        return;
    }
    func_800FCEB4(0);
}
