#include "common.h"

#ifndef TARGET_PC /* the PC names the fields of port_decls.h's AnimChannel */
typedef struct { s32 w[0x30]; } E;
extern u8 D_80069F22[];
extern u8 D_80069F23[];
extern E D_80069F78[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
extern void func_8000093C(s32);
#endif
extern void func_80010BD8();
extern void func_80011BAC();
extern void func_80036CD0(void *, s32, s32);

#ifdef TARGET_PC
/* PC: the same steps on port_decls.h's AnimChannel, whose buffers are addresses. */
void func_80011EE0(void) {
    AnimChannel *c;

    for (c = D_80069F20; c < D_80069F20 + 4; c++) {
        if (c->busy != 0) {
            func_80036CD0(c->mq[c->cur ^ 1], 0, 1);
        }
        func_8000093C(c->buf[0]);
        c->buf[0] = NULL;
        func_8000093C(c->buf[1]);
        c->buf[1] = NULL;
    }
    func_80011BAC();
    func_80010BD8();
}
#else
void func_80011EE0(void) {
    u32 i = 0;
    E *base = D_80069F78;
    s32 *p2 = base->w - 19;
    s32 *p1 = base->w - 20;
    E *p3 = base;
    s32 off = 0;
    do {
        if (D_80069F23[off] != 0) {
            func_80036CD0((u8 *)p3 + (D_80069F22[off] ^ 1) * 0x18, 0, 1);
        }
        p3++;
        off += 0xC0;
        func_8000093C(*p1);
        *p1 = 0;
        i++;
        p1 += 0x30;
        func_8000093C(*p2);
        *p2 = 0;
        p2 += 0x30;
    } while (i < 4);
    func_80011BAC();
    func_80010BD8();
}
#endif
