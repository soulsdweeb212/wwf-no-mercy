#include "common.h"

typedef struct E_ {
    char p0[4]; u8 *pc; char p8[4]; int f0C; char p10[0x24]; int f34; int f38; int f3C; int f40; int f44; char p48[0x2C];
    int f74; char p78[0x22]; u16 h9A; char p9C[0xE]; u16 hAA; u16 hAC; char pAE[9]; u8 bB7; char pB8[3]; u8 bBB; char pBC[0x16]; u8 bD2; u8 bD3; char pD4[0x68];
} E;
typedef u8 *(*Fn)(E *, u8 *);
extern E *D_8008D28C;
extern int D_8008D284;
extern char D_80052E74[];
extern int func_80029A04();
extern void func_80027BEC();
extern void func_80028ED8();
extern void func_80028F9C();

int func_80027244(int arg0, int arg1) {
    E *e;
    int i;
    int id;
    u8 *p, *q;
    u8 c, t;
    int v;
    id = func_80029A04();
    e = D_8008D28C;
    for (i = 0; i < D_8008D284; i++, e++) {
        if (e->f44 == id && e->f74 == arg0 && e->pc != 0) {
        again:
            p = e->pc;
            c = *p;
            if (c >= 0x80) {
                if (c != 0xAB || p[1] != arg1) {
                    e->pc = (*(Fn *)(D_80052E74 + ((c & 0x7F) << 2)))(e, p + 1);
                } else {
                    e->f3C = e->f0C;
                    if (e->pc != 0) {
                        int a0 = e->pc[2];
                        u8 *a1 = e->pc + 3;
                        if (a0 >= 0x80) {
                            a0 &= 0x7F;
                            a0 <<= 8;
                            a0 |= e->pc[3];
                            a1 = e->pc + 4;
                        }
                        e->hAA = 0;
                        e->h9A = a0;
                        e->pc = a1;
                        e->f0C -= a0 << 8;
                    }
                    e->f40 = e->f0C;
                    if (e->f38 != 0) func_80028ED8(e);
                    if (e->f34 != 0) func_80028F9C(e);
                    continue;
                }
            } else {
                e->pc = p + 1;
                if (e->bD2 != 0) {
                    e->pc = p + 2;
                    t = p[1];
                    e->bBB = t;
                    if (t >= 0x80) {
                        e->bBB = t & 0x7F;
                        e->bD2 = 0;
                        e->bD3 = e->bBB;
                    }
                } else {
                    e->bBB = e->bD3;
                }
                v = e->hAC;
                if (v == 0 || e->bB7 != 0) {
                    q = e->pc;
                    e->bB7 = 0;
                    e->pc = q + 1;
                    c = *q;
                    if (c < 0x80) {
                        e->h9A = c;
                    } else {
                        e->pc = q + 2;
                        e->h9A = q[1] + ((c & 0x7F) << 8);
                    }
                } else {
                    e->h9A = v;
                }
                e->f0C += e->h9A << 8;
            }
            if (e->pc != 0) goto again; /* goto kept: any C loop adds LOOP notes, flow then counts arg1's compare at depth 3 (refs 3 -> 4) and global alloc gives arg1 s4 instead of arg0 */
            e->f3C = e->f0C;
            if (e->pc != 0) {
                int a0 = e->pc[2];
                u8 *a1 = e->pc + 3;
                if (a0 >= 0x80) {
                    a0 &= 0x7F;
                    a0 <<= 8;
                    a0 |= e->pc[3];
                    a1 = e->pc + 4;
                }
                e->hAA = 0;
                e->h9A = a0;
                e->pc = a1;
                e->f0C -= a0 << 8;
            }
            e->f40 = e->f0C;
            if (e->f38 != 0) func_80028ED8(e);
            if (e->f34 != 0) func_80028F9C(e);
        }
    }
    func_80027BEC(id);
    return id;
}
