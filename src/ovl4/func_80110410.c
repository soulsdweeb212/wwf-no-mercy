#include "common.h"

typedef struct { f32 x, y, z; } V;
typedef struct { char p0[0x38]; s32 f38; } Sub2E4;
typedef struct E {
    char p0[0x18]; s32 f18; char p1C[0x64]; u16 h80; u16 h82; u16 h84; u16 h86; char p88[0x52]; s16 hDA; char pDC[0x13]; u8 bEF; char pF0[6]; u8 bF6; char pF7[0x15]; s32 f10C; char p110[0x10]; V f120; char p12C[0x1B8]; SLOT_OF(Sub2E4) f2E4; char p2E8[0x20]; s16 h308;
} E;
#ifdef TARGET_PC /* on PC, f2C and f30 hold 4-byte handles */
typedef struct {
    char p0[0x14]; s32 f14; char p18[8]; u16 h20; u16 h22; char p24[4]; u16 h28; char p2A[2]; u32 f2C; u32 f30;
} A;
#else
typedef struct { char p0[0x14]; s32 f14; char p18[8]; u16 h20; u16 h22; char p24[4]; u16 h28; char p2A[2]; E *f2C; E *f30; } A;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(E *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(E *, s32);
#endif
s32 func_800EB970(E *, E *, f32, s32 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80110880 */
void func_80110880(E *, E *, u16);
#endif
s32 func_801109D8(A *);
s32 func_80111918(E *, s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_80132700 */
f32 func_8012EA74(V *, V *);
s32 func_80132700(V *, s32, V *);
#endif
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern f64 D_80150880;

s32 func_80110410(A *a) {
    V sp18;
    s32 sp28;
    E *p;
    E *q;
    s32 s2;
    s32 mask;
    s32 x;
    u16 h;
    f32 f;
    f32 d;

    p = SLOT_PTR(E, a->f2C);
    if (p->h86 & 0x20) {
        func_80110880(p, SLOT_PTR(E, a->f30), a->h22);
        return 0;
    }
    if (!(D_800A9950 & 0x400)) {
        if ((p->h82 & 2) && (SLOT_PTR(E, a->f30)->h82 & 0x44) && (a->h20 & 0x8000) && (SLOT_PTR(Sub2E4, p->f2E4)->f38 & 0x10000)) {
            func_800EB6D4(p, 0x76);
            return 1;
        }
        if ((p->h82 & 1) && (SLOT_PTR(E, a->f30)->h82 & 0x44)) {
            s2 = 0;
#ifdef TARGET_PC
            /* PC: the N64 reads the two 16-bit fields at +0x84 and +0x86 as one number. 0xA lies in its low half,
             * which is h86. */
            if ((SLOT_PTR(Sub2E4, p->f2E4)->f38 & 0x800) && ((a->h20 & 0x8000) || a->f14) && (p->h86 & 0xA) == 2) {
#else
            if ((SLOT_PTR(Sub2E4, p->f2E4)->f38 & 0x800) && ((a->h20 & 0x8000) || a->f14) && (*(s32 *)&p->h84 & 0xA) == 2) {
#endif
                s2 = 0x10B;
            }
            if ((SLOT_PTR(Sub2E4, p->f2E4)->f38 & 0x200) && (a->h20 & 0x8000) && !(p->h86 & 2)) {
                s2 = 0x109;
            }
            if ((SLOT_PTR(Sub2E4, p->f2E4)->f38 & 0x400) && (a->h20 & 0x8000) && (p->h86 & 2)) {
                s2 = 0x10A;
            }
            if (s2) {
                p->hDA = func_80132700(&p->f120, p->f10C, &sp18);
                if (s2 == 0x10B) {
                    f = 180.0f;
                } else {
                    mask = 4;
                    if (s2 == 0x10A) {
                        mask = 8;
                    }
                    f = 180.0f;
                    if (SLOT_PTR(Sub2E4, p->f2E4)->f38 & mask) {
                        f = 390.0f;
                    }
                }
                d = func_8012EA74(&p->f120, &sp18);
                if (d <= f && f - d <= D_80150880) {
                    p->h308 = s2;
                    func_800EB6D4(p, 0x71);
                    return 1;
                }
                return 0;
            }
        }
    }
#ifdef TARGET_PC
    /* PC: as above, 0xA lies in the low half of the number at +0x84, which is h86. */
    if ((p->h82 & SLOT_PTR(E, a->f30)->h82 & 1) && (SLOT_PTR(Sub2E4, p->f2E4)->f38 & 0x80000) && (p->h86 & 0xA) == 2 &&
#else
    if ((p->h82 & SLOT_PTR(E, a->f30)->h82 & 1) && (SLOT_PTR(Sub2E4, p->f2E4)->f38 & 0x80000) && (*(s32 *)&p->h84 & 0xA) == 2 &&
#endif
        (a->h22 & 0x8000) && func_80111918(p, 0)) {
        func_800EB5E0(p, 0x78);
        return 1;
    }
    if ((p->h82 & SLOT_PTR(E, a->f30)->h82 & 0x3C5) && (a->h20 & 0x4000) && func_800EB970(p, SLOT_PTR(E, a->f30), 180.0f, &sp28, 1)) {
        sp28 = func_8012E0DC(func_8012E294(sp28, p->f10C));
        if (sp28 < 0x200) {
            q = SLOT_PTR(E, a->f30);
#ifdef TARGET_PC
            /* PC: the N64 reads the two 16-bit fields at +0x80 and +0x82 as one number. 0x2400000 and 0x400000 lie
             * in its high half, which is h80: 0x240 and 0x40 there. */
            if ((q->bF6 & 5) || (q->h80 & 0x240) == 0x40) {
#else
            if ((q->bF6 & 5) || (*(s32 *)&q->h80 & 0x2400000) == 0x400000) {
#endif
                func_800EB6D4(p, 0x2A);
                return 1;
            }
        }
    }
    if (func_801109D8(a)) {
        return 1;
    }
    if (p->h82 & 0x3C5) {
        h = a->h20;
        if (h & 0x10) {
            func_800EB6D4(p, 6);
            return 1;
        }
        if (h & 0x20) {
            p->f18 = 4;
            return 1;
        }
        if (h & 0x4000) {
            if ((D_80097EC0 & 0x10000) && (SLOT_PTR(E, a->f30)->h82 & 0x400)) {
                func_800EB6D4(p, 0xCB);
                return 1;
            }
            x = 7;
            if (p->bEF & 1) {
                x = 8;
            }
            func_800EB6D4(p, x);
            return 1;
        }
        if ((h & 0x8000) && (a->h28 & 0x8000) && (SLOT_PTR(Sub2E4, SLOT_PTR(E, a->f2C)->f2E4)->f38 & 0x1800000)) {
            func_800EB6D4(p, 0x50);
            p->f18 = 8;
            return 1;
        }
    }
    if (a->h22 & 0xF00) {
        p->f18 = 3;
    }
    return 0;
}
