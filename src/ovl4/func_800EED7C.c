#include "common.h"

typedef struct {
    char pad0[0x18];
    s32 state;
    char pad1C[0x80];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    s16 unkA4;
    char padA6[0x26];
    s16 unkCC;
    char padCE[0x22];
    u8 unkF0;
    char padF1[0xB];
    f32 pos[3];
    s32 unk108;
    s32 unk10C;
    char pad110[0x10];
    f32 unk120;
    f32 unk124;
    f32 unk128;
    char pad12C[0x15C];
    char unk288[0x10];
    s32 unk298;
    char pad29C[0x50];
    u8 unk2EC;
} Wr;
typedef struct { char pad[0x2C]; Wr *p; Wr *q; } Fx;
extern s32 D_8014D1D8[];
extern f64 D_8014E9D8;
void func_8012C974(Wr *, Wr *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 */
void func_8012C9B0(Wr *, Wr *, s32, f32, s32, s32);
#endif
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(f32 *, f32 *, s32, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, void *);
#endif
void func_8012F660(Fx *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80131BD0 */
void func_8012F848(Wr *, s32, s32);
void func_80131BD0(Wr *, void *);
#endif

void func_800EED7C(Fx *t) {
    f32 v[3];
    f32 f;
    s32 a1;

    switch (t->p->state) {
    case 0:
        func_8012F848(t->p, 0x321B, 2);
        t->p->unk298 = func_8012E294(func_8012E13C(D_8014D1D8[t->p->unkCC], 0x800), t->p->unk10C) / (t->p->unk2EC - 1);
        t->p->state++;
        break;
    case 1:
        t->p->unk10C = func_8012E13C(t->p->unk10C, t->p->unk298);
        t->q->unk10C = func_8012E13C(t->q->unk10C, t->p->unk298);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 73.5f;
        func_8012E374(t->q->pos, v, t->q->unk10C, t->p->pos);
        if (t->p->unkA2 == 1) {
            func_8012EAC4(D_8014D1D8[t->p->unkCC], 9.0f, t->p->unk288);
            func_8012F848(t->p, 0x321D, 0);
            t->p->state++;
        }
        func_8012C974(t->p, t->q, 0, 1.0f, 2);
        break;
    case 2:
        func_80131BD0(t->p, t->p->unk288);
        switch (t->p->unkCC) {
        case 0:
        case 2:
            f = func_8012E0F0(t->p->unk128);
            break;
        case 1:
        case 3:
            f = func_8012E0F0(t->p->unk120);
            break;
        }
        if (f > D_8014E9D8) {
            t->p->unk9C |= 1;
            a1 = 0x321F;
            if (t->q->unkF0 & 4) {
                t->p->unk9C |= 2;
                t->p->state++;
                a1 = 0x3221;
            }
            func_8012F848(t->p, a1, 6);
            t->p->state++;
        }
        func_8012C974(t->p, t->q, 0, 1.0f, 2);
        break;
    case 3:
        if (t->p->unkA4 >= 0xE) {
            func_8012C9B0(t->p, t->q, 0, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(t, 0);
        break;
    case 4:
        if (t->p->unkA4 >= 0x2D) {
            func_8012C9B0(t->p, t->q, 0, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(t, 0x264);
        break;
    }
}
