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
#ifdef TARGET_PC
    f32 unk288[4]; /* PC: func_8012EAC4 writes floats here, and port_decls.h declares it so. */
#else
    char unk288[0x10];
#endif
    s32 unk298;
    char pad29C[0x50];
    u8 unk2EC;
} Wr;
typedef struct { char pad[0x2C]; SLOT_OF(Wr) p; SLOT_OF(Wr) q; } Fx;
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

    switch (SLOT_PTR(Wr, t->p)->state) {
    case 0:
        func_8012F848(SLOT_PTR(Wr, t->p), 0x321B, 2);
#ifdef TARGET_PC
        /* PC: the same text on more lines, because the macros of port.h make it long. */
        SLOT_PTR(Wr, t->p)->unk298 = func_8012E294(func_8012E13C(D_8014D1D8[SLOT_PTR(Wr, t->p)->unkCC], 0x800),
                                                   SLOT_PTR(Wr, t->p)->unk10C) / (SLOT_PTR(Wr, t->p)->unk2EC - 1);
#else
        t->p->unk298 = func_8012E294(func_8012E13C(D_8014D1D8[t->p->unkCC], 0x800), t->p->unk10C) / (t->p->unk2EC - 1);
#endif
        SLOT_PTR(Wr, t->p)->state++;
        break;
    case 1:
        SLOT_PTR(Wr, t->p)->unk10C = func_8012E13C(SLOT_PTR(Wr, t->p)->unk10C, SLOT_PTR(Wr, t->p)->unk298);
        SLOT_PTR(Wr, t->q)->unk10C = func_8012E13C(SLOT_PTR(Wr, t->q)->unk10C, SLOT_PTR(Wr, t->p)->unk298);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 73.5f;
        func_8012E374(SLOT_PTR(Wr, t->q)->pos, v, SLOT_PTR(Wr, t->q)->unk10C, SLOT_PTR(Wr, t->p)->pos);
        if (SLOT_PTR(Wr, t->p)->unkA2 == 1) {
            func_8012EAC4(D_8014D1D8[SLOT_PTR(Wr, t->p)->unkCC], 9.0f, SLOT_PTR(Wr, t->p)->unk288);
            func_8012F848(SLOT_PTR(Wr, t->p), 0x321D, 0);
            SLOT_PTR(Wr, t->p)->state++;
        }
        func_8012C974(SLOT_PTR(Wr, t->p), SLOT_PTR(Wr, t->q), 0, 1.0f, 2);
        break;
    case 2:
        func_80131BD0(SLOT_PTR(Wr, t->p), SLOT_PTR(Wr, t->p)->unk288);
        switch (SLOT_PTR(Wr, t->p)->unkCC) {
        case 0:
        case 2:
            f = func_8012E0F0(SLOT_PTR(Wr, t->p)->unk128);
            break;
        case 1:
        case 3:
            f = func_8012E0F0(SLOT_PTR(Wr, t->p)->unk120);
            break;
        }
        if (f > D_8014E9D8) {
            SLOT_PTR(Wr, t->p)->unk9C |= 1;
            a1 = 0x321F;
            if (SLOT_PTR(Wr, t->q)->unkF0 & 4) {
                SLOT_PTR(Wr, t->p)->unk9C |= 2;
                SLOT_PTR(Wr, t->p)->state++;
                a1 = 0x3221;
            }
            func_8012F848(SLOT_PTR(Wr, t->p), a1, 6);
            SLOT_PTR(Wr, t->p)->state++;
        }
        func_8012C974(SLOT_PTR(Wr, t->p), SLOT_PTR(Wr, t->q), 0, 1.0f, 2);
        break;
    case 3:
        if (SLOT_PTR(Wr, t->p)->unkA4 >= 0xE) {
            func_8012C9B0(SLOT_PTR(void, t->p), SLOT_PTR(void, t->q), 0, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(t, 0);
        break;
    case 4:
        if (SLOT_PTR(Wr, t->p)->unkA4 >= 0x2D) {
            func_8012C9B0(SLOT_PTR(void, t->p), SLOT_PTR(void, t->q), 0, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(t, 0x264);
        break;
    }
}
