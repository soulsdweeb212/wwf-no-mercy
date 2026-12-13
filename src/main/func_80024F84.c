#include "common.h"

typedef struct R {
    u8 s0, s1;
    s8 s2, s3;
    f32 a, b, c;
    s32 d, e, f, g;
    f32 h, i, j;
    char pad[0x8C - 0x2C];
} R;
typedef struct Flags { u32 flags; } Flags;
typedef struct Obj { s32 *unk0; char pad[0x10]; Flags *unk14; char pad18[0xC4]; } Obj;
typedef struct Q { f32 f; char pad[0xB20]; } Q;
typedef struct V { f32 a, b, c; s32 d, e, f, g; } V;
extern R D_800A9C70[];
extern Obj D_80084630[];
extern u8 D_800528F0[], D_80052CE4[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80052D24 and D_80084DF0 */
extern s32 D_80052D24[], D_80084DF0[];
#endif
#ifdef TARGET_PC
extern void *D_80052D24[]; /* PC: the table's entries are addresses, s32 on the N64. */
#endif
extern s8 D_800A98C0, D_80088268[];
extern u8 D_80092B5C[];
extern Q D_800A11A8[], D_800A196C[], D_800A1970[], D_800A1974[];
extern f64 D_80055E50;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010688 */
void func_80010688(void *, s32, s32, s32);
#endif
void func_8002360C(s32, s32);
s32 func_80036110(void);

void func_80024F84(s16 arg0, s16 arg1, s32 arg2, V *arg3) {
    s8 v = arg2;
    s32 t0 = 0;
    Obj *o = &D_80084630[arg0];
    s32 a;
    s16 w = arg2;

    if (w != D_800A9C70[arg0].s3) {
        if ((u16)arg2 < 0x21) {
            D_800A9C70[arg0].s1 = D_800528F0[w];
            if (w < 0x1F) {
                if (w == 0x19) {
                    D_80084630[7].unk14->flags &= ~0x80;
                    D_80084630[8].unk14->flags &= ~0x80;
                } else {
                    o->unk14->flags &= ~0x80;
                    func_80010688(o, D_80052D24[w], D_80084DF0[w], 0);
                }
            } else if (w == 0x1F) {
                o->unk14->flags &= ~0x80;
                func_8002360C(arg0, 6);
            } else {
                o->unk14->flags &= ~0x80;
                if (D_800A98C0 == 0) {
                    D_80088268[arg0] = func_80036110() % 8;
                }
                func_8002360C(arg0, D_80052CE4[D_80088268[arg0]]);
            }
        } else {
            v = -1;
            D_800A9C70[arg0].s1 = 0;
            o->unk14->flags |= 0x80;
        }
        t0 = 1;
        D_800A9C70[arg0].s0 = 0;
        D_800A9C70[arg0].s3 = v;
    }
    if (arg1 != D_800A9C70[arg0].s2) {
        if (arg1 >= 0) {
            o->unk0 = (s32 *)(D_80092B5C + arg1 * 0x1810);
            D_800A9C70[arg0].g = 0;
            D_800A9C70[arg0].d = 0;
            D_800A9C70[arg0].e = 0;
            D_800A9C70[arg0].f = 0;
            t0 = 1;
        } else {
            o->unk0 = 0;
            D_800A9C70[arg0].g = D_800A11A8[D_800A9C70[arg0].s2].f * D_80055E50;
            D_800A9C70[arg0].d = D_800A196C[D_800A9C70[arg0].s2].f * D_80055E50;
            D_800A9C70[arg0].e = D_800A1970[D_800A9C70[arg0].s2].f * D_80055E50;
            D_800A9C70[arg0].f = D_800A1974[D_800A9C70[arg0].s2].f * D_80055E50;
            D_800A9C70[arg0].a = D_800A9C70[arg0].h;
            D_800A9C70[arg0].b = D_800A9C70[arg0].i;
            D_800A9C70[arg0].c = D_800A9C70[arg0].j;
            if (arg3 != 0) {
                arg3->a = -D_800A9C70[arg0].a;
                arg3->b = D_800A9C70[arg0].b;
                arg3->c = D_800A9C70[arg0].c;
                arg3->d = D_800A9C70[arg0].d;
                arg3->e = D_800A9C70[arg0].e;
                arg3->f = D_800A9C70[arg0].f;
                arg3->g = D_800A9C70[arg0].g;
            }
        }
        D_800A9C70[arg0].s2 = arg1;
    } else if (D_800A9C70[arg0].s2 == -1 && D_800A9C70[arg0].s3 != -1) {
        if (arg3 != 0) {
            D_800A9C70[arg0].a = -arg3->a;
            D_800A9C70[arg0].b = arg3->b;
            D_800A9C70[arg0].c = arg3->c;
            D_800A9C70[arg0].d = arg3->d;
            D_800A9C70[arg0].e = arg3->e;
            D_800A9C70[arg0].f = arg3->f;
            D_800A9C70[arg0].g = arg3->g;
        }
    }
    if ((((u32)~(s32)arg1) >> 31) & t0) {
        a = D_800A9C70[arg0].s3;
        if (a < 0xB) {
            D_800A9C70[arg0].a = -20.0f;
            D_800A9C70[arg0].b = -5.0f;
            D_800A9C70[arg0].c = 30.0f;
        } else if (a == 0x16) {
            D_800A9C70[arg0].a = 5.0f;
            D_800A9C70[arg0].b = -5.0f;
            D_800A9C70[arg0].c = 45.0f;
        } else if (a == 0x19) {
            D_800A9C70[arg0].a = 0.0f;
            D_800A9C70[arg0].b = 0.0f;
            D_800A9C70[arg0].c = 0.0f;
        } else if (a == 0x1D) {
            D_800A9C70[arg0].a = -20.0f;
            D_800A9C70[arg0].b = -5.0f;
            D_800A9C70[arg0].c = -10.0f;
        } else if (a < 0x1A) {
            D_800A9C70[arg0].a = 10.0f;
            D_800A9C70[arg0].b = -5.0f;
            D_800A9C70[arg0].c = 40.0f;
        } else if (a < 0x1F) {
            D_800A9C70[arg0].a = -20.0f;
            D_800A9C70[arg0].b = -5.0f;
            D_800A9C70[arg0].c = 30.0f;
        } else {
            D_800A9C70[arg0].a = 0.0f;
            D_800A9C70[arg0].b = 0.0f;
            D_800A9C70[arg0].c = 0.0f;
        }
    }
}
