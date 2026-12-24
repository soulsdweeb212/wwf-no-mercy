#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13; /* 1 = another entry follows */
} Ent;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[3];
    u8 unkF;
} Arg;

#ifdef TARGET_PC
/* PC: the bracket's paths and their steps are port_decls.h's MenuBracketPath and MenuBracketStep, with the fields of
 * this file's views. */
typedef MenuBracketStep Pair;
typedef MenuBracketPath Count;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    Pair *unkC;
} Count;
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Node;

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A;
} Pad;

#ifdef TARGET_PC
/* PC: the u16 that this file reads at D_8009EDB0 + 0x1A is the buttons pressed of port 3 of the main program's
 * PadRecord D_8009EDA0[4] (0x10 + 0x1A = 3 * 0xC + 6). */
extern PadRecord D_8009EDA0[4];
#else
extern Pad D_8009EDB0;
#endif
extern Ent *D_80151508[];
extern Ent *D_8015152C[];
extern void *D_801511C0[];
extern void *D_801513C0[];
extern void *D_80151454[];
extern void *D_801514DC[];
extern Count *D_801511D4[];
extern Node *D_801511F8[];
extern Node *D_8015123C[];
extern s32 D_80151558;
extern s32 D_8015155C;
extern s32 D_80151560;
extern s32 D_80151564;
extern s32 D_80151568;
extern s32 D_8015156C;

void func_80146FE8_ovl3(Ent *, Count *, s32, s32);
void func_80147040_ovl3(Node *, Node *, s32);
void func_80147098_ovl3(s32, s32, s32, Ent *, Ent *, Count *, Count *, Node *, s32, s32, s32);
void func_801472C4_ovl3(Gfx **, void **, s32, s32, s32, Ent *, Ent *, Count *, Count *, Node *, s32, s32, void *, void *, void *, void *, Arg *, s32);

/* func_80146AF0_ovl3 - name: drawBracketGrowth(gfx, vtx, info)
 *
 * Animates the bracket line of the current match: when the match changes, resets the counters; A or B pressed (0x8000
 * or 0x4000 in the u16 at D_8009EDB0 +0x1A) starts it (D_8015156C 1 or 2); draws the step (func_801472C4_ovl3) and
 * moves the counters on (D_80151568 up to 0x40).
 */
void func_80146AF0_ovl3(Gfx **arg0, void **arg1, Arg *arg2) {
    Gfx *g;
    void *v;
    s32 i;

    if (D_80151558 != arg2->unk4 + arg2->unk8) {
        if (D_8015155C > 0) {
            func_80146FE8_ovl3(D_80151508[D_8015155C], D_801511D4[D_8015155C], D_8015155C, 0);
        }
        if (D_80151560 > 0) {
            func_80146FE8_ovl3(D_8015152C[D_80151560], D_801511D4[D_80151560], D_80151560, 1);
        }
        D_80151564 = 0;
        D_80151558 = arg2->unk4 + arg2->unk8;
        D_8015155C = arg2->unk4;
        D_80151560 = arg2->unk8;
        for (i = 0; i < 2; i++) {
            func_80147040_ovl3(D_8015123C[D_80151558], D_801511F8[D_80151558], D_80151558);
        }
    }
    g = *arg0;
    v = *arg1;
    if (D_80151564 != -1) {
        if (D_8015156C == 0) {
#ifdef TARGET_PC
            /* PC: D_8009EDA0[3].pressed, as above. */
            if (D_8009EDA0[3].pressed & 0x8000) {
                D_8015156C = 1;
            } else if (D_8009EDA0[3].pressed & 0x4000) {
                D_8015156C = 2;
            }
#else
            if (D_8009EDB0.unk1A & 0x8000) {
                D_8015156C = 1;
            } else if (D_8009EDB0.unk1A & 0x4000) {
                D_8015156C = 2;
            }
#endif
        }
        if (D_8015156C != 0) {
            if (D_8015156C == 1) {
                func_801472C4_ovl3(&g, &v, D_80151558, D_8015155C, D_80151560, D_80151508[D_8015155C], D_8015152C[D_80151560],
                                   D_801511D4[D_8015155C], D_801511D4[D_80151560], D_8015123C[D_80151558], D_8015156C, D_80151564,
                                   D_801511C0[0], D_80151454[0], D_801513C0[0], D_801514DC[0], arg2, D_80151568);
            } else if (D_8015156C == 2) {
                func_801472C4_ovl3(&g, &v, D_80151558, D_8015155C, D_80151560, D_80151508[D_8015155C], D_8015152C[D_80151560],
                                   D_801511D4[D_8015155C], D_801511D4[D_80151560], D_8015123C[D_80151558], D_8015156C, D_80151564,
                                   D_801511C0[0], D_80151454[0], D_801513C0[0], D_801514DC[0], arg2, D_80151568);
            }
            D_80151568++;
        }
        if (D_80151568 == 0x20 || D_80151568 == 0x40) {
            if (D_8015156C == 1) {
                func_80147098_ovl3(D_80151558, D_8015155C, D_80151560, D_80151508[D_8015155C], D_8015152C[D_80151560],
                                   D_801511D4[D_8015155C], D_801511D4[D_80151560], D_8015123C[D_80151558], D_8015156C, D_80151564,
                                   D_80151568);
            } else if (D_8015156C == 2) {
                func_80147098_ovl3(D_80151558, D_8015155C, D_80151560, D_80151508[D_8015155C], D_8015152C[D_80151560],
                                   D_801511D4[D_8015155C], D_801511D4[D_80151560], D_8015123C[D_80151558], D_8015156C, D_80151564,
                                   D_80151568);
            }
        }
        if (D_80151568 == 0x40) {
            D_80151568 = 0;
            D_8015156C = 0;
            D_80151564++;
            if (D_80151564 >= D_80151558 - 1) {
                D_80151564 = -1;
            }
        }
    }
    *arg0 = g;
    *arg1 = v;
}
