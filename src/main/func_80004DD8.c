#include "common.h"

typedef struct { int a; char pad[0x1c]; unsigned short n; } B;
extern short func_80004B7C(short, short, short);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80062C20, an address (u8 *) */
extern int D_80062C20;
#endif
extern unsigned int D_80062C24;
extern B D_80062CB0;
extern int D_80062CB4;
extern short D_80062FF0[];

int func_80004DD8(void) {
    int a1 = -1;
    short a2;
    unsigned short s1;
    short s0;
    B *p;

    if (D_80062C20 != 0) {
        p = &D_80062CB0;
        if (p->a == 0 && D_80062CB4 == 1) {
            a1 = 1;
        } else {
            s1 = p->n;
            a2 = D_80062C24 % 120;
            if (a2 == 0) {
                a2 = 120;
            }
            while ((short)s1 > 0) {
                s1--;
                s0 = s1;
                a1 = func_80004B7C(D_80062FF0[s0], s0, a2);
                if (a1 == -1) break;
                a2 = 120;
                if (s0 <= 0) break;
            }
        }
    }
    return a1;
}
