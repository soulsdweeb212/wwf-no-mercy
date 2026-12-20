#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the header D_80062CA8, a FlashPage */
typedef struct { int a; char pad[0x1c]; unsigned short n; } B;
#endif
extern short func_80004B7C(short, short, short);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80062C20, an address (u8 *) */
extern int D_80062C20;
#endif
extern unsigned int D_80062C24;
#ifndef TARGET_PC /* on PC, see above */
extern B D_80062CB0;
extern int D_80062CB4;
#endif
extern short D_80062FF0[];

#ifdef TARGET_PC
/* PC: the header is port_decls.h's FlashPage D_80062CA8. The N64 reads the save counter's high half through B and its
 * low half as D_80062CB4: a counter of 1 is a flash that func_80004CE4 has just made new. B's n is the header's chunk
 * count. */
int func_80004DD8(void) {
    int a1 = -1;
    short a2;
    unsigned short s1;
    short s0;
    FlashHeader *header;

    if (D_80062C20 != 0) {
        header = &D_80062CA8.data.header;
        if (header->saveCount.high == 0 && header->saveCount.low == 1) {
            a1 = 1;
        } else {
            s1 = header->chunkCount;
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
#else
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
#endif
