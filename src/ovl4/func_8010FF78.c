#include "common.h"

typedef struct { f32 x, y, z; } V;
typedef struct { char p0[0x18]; V v18; char p24[4]; u16 h28; } Sub348;
typedef struct {
    char p0[0x24]; s32 f24; char p28[0x38]; s32 f60; char p64[0x1E]; u16 h82; char p84[2]; u16 h86; char p88[2]; u16 h8A; char p8C[0x40]; s16 hCC; char pCE[0x22]; u8 bF0; char pF1[0x2F]; V f120; char p12C[0x15C]; V f288; char p294[0xB4]; SLOT_OF(Sub348) f348;
} E;
typedef struct { char p0[0x20]; u16 h20; char p22[0xA]; SLOT_OF(E) f2C; } A;
s32 func_80110308(E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012BE50 */
s32 func_8012BE50(V *, s32);
#endif
s32 func_8012BF50(E *, V *, s32);
u16 func_8012C884(E *, s32, V *);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012EAC4 */
s32 func_8012EA9C(V *, V *);
void func_8012EAC4(s32, f32, V *);
#endif
s32 func_8012EC28(V *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 and func_80131C40 */
f32 func_8012EF14(V *, V *);
f32 func_80131C40(E *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131DC8, func_80132700, func_80132EEC and func_80132F90 */
s32 func_80131DC8(E *, u16);
void func_80132700(V *, s32, V *);
s32 func_80132EEC(u16);
s32 func_80132F90(u16);
#endif
extern V D_8014D1A8[];
extern s32 D_8014D1D8[];
extern s32 D_8014D1E8[];
extern s32 D_8014D1F8[];
extern f64 D_80150860;

s32 func_8010FF78(A *a, s32 *arg1) {
    V sp10;
    E *p;
    s16 x;
    s32 r;
    s32 n;
    V *q;
    Sub348 *t;

    p = SLOT_PTR(E, a->f2C);
    p->h86 = 0;
    p->h8A &= 0xFFFB;
    p->bF0 &= 0xFD;
    if (a->h20 & 0xF00) {
        x = func_80132F90(a->h20);
        p->hCC = x;
        if (x == -1) {
            p->h86 |= 3;
        } else if (p->h82 & 1) {
            if (x == func_8012BE50(&p->f120, 2)) {
                return 0;
            }
            p->h86 |= 0xA;
        } else {
            p->h86 |= 0x13;
        }
    } else {
        p->h86 = 4;
    }
    if (p->h86 & 1) {
        if (p->h82 & 2) {
            r = func_80131DC8(p, a->h20);
            if (r == 0) {
                return 0;
            }
            n = p->f60;
            if (r == 1) {
                n--;
                p->h8A |= 4;
            } else {
                n++;
            }
            p->hCC = n & 3;
            *arg1 = D_8014D1D8[n & 3];
        } else if (p->h86 & 0x10) {
            *arg1 = D_8014D1F8[p->hCC];
        } else {
            x = func_80132EEC(a->h20);
            p->hCC = x;
            *arg1 = D_8014D1D8[x];
            if (func_80110308(p)) {
                p->h86 |= 0x1000;
            }
        }
    }
    if (p->h86 & 4) {
        if (p->h82 & 1) {
            func_80132700(&p->f120, p->f24, &sp10);
            x = func_8012BE50(&sp10, 0);
            p->hCC = x;
            if (x == -1) {
                p->hCC = func_8012EC28(&sp10);
                *arg1 = p->f24;
                p->h86 |= 1;
            } else {
                p->h86 |= 8;
            }
        } else if (p->h82 & 2) {
            n = p->f60;
            if (func_8012E294(D_8014D1E8[n], p->f24) < 0) {
                n--;
                p->h8A |= 4;
            } else {
                n++;
            }
            p->hCC = n & 3;
            *arg1 = D_8014D1D8[n & 3];
            p->h86 |= 1;
        } else {
            p->h86 |= 1;
            *arg1 = p->f24;
        }
    }
    if (p->h86 & 8) {
        *arg1 = func_8012EA9C(&p->f120, &D_8014D1A8[p->hCC]);
    }
    q = &p->f288;
    func_8012EAC4(*arg1, func_80131C40(p, 8), q);
    if (func_8012BF50(p, q, -1) != -1) {
        return 0;
    }
    if (p->h86 & 1) {
        if (p->h86 & 0x1000) {
            return 1;
        }
        if (!func_8012C884(p, 2, q)) {
            return 1;
        }
        t = SLOT_PTR(Sub348, p->f348);
        if ((t->h28 & 0x10) && func_8012EF14(q, &t->v18) < D_80150860) {
            return 1;
        }
        return 0;
    }
    return 1;
}
