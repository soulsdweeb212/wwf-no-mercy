#include "common.h"

typedef struct B_ {
    char p0[0x14]; int f14; int f18; char p1c[0x48]; int f64; char p68[0x10]; int f78; char p7c[0xE]; u16 h8A;
    char p8c[0x18]; s16 hA4; char pa6[0x253]; u8 b2F9;
} B;
typedef struct { char p0[0x2C]; SLOT_OF(B) b; SLOT_OF(B) c; } T;
#ifdef TARGET_PC
/* PC: func_8012C474's third argument. The N64 loads the word and passes it in a2 as it is (lw a2); the ROM's words here
 * are floats (1.0f to 10.0f), and the PC must pass a float as one. */
extern f32 D_8014D268[];
#else
extern int D_8014D268[];
#endif
#ifdef TARGET_PC
extern int func_80130170(B *); /* PC: with its parameter */
#else
extern int func_80130170();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C474 */
extern void func_8012C474();
#endif

void func_8012C244(T *t, int a1, int a2, int a3) {
    int s1;
    int mask = 1;
    int i = 0;
    int neg;
    int pad[2];
    B *b = SLOT_PTR(B, t->b);
    int n = b->f18;
    if (n > 0) {
        do {
            i++;
            mask <<= 1;
        } while (i < n);
    }
    if (a3 & mask) {
        s1 = 0;
        neg = -1;
        if (b->f14 == 0x51) {
            int v = b->f78;
            if (!(v & 0x100) && (v & 0x600)) {
                int w;
                if (v & 0x200) w = SLOT_PTR(B, t->c)->f64 & 1;
                else w = b->f64 & 1;
                s1 = 0x300;
                if (w) s1 = 0xC00;
            }
        }
        if (b->f14 == 0x52) {
            B *c = SLOT_PTR(B, t->c);
            int v = c->f78;
            if (!(v & 0x100) && (v & 0x600)) {
                int w;
                if (v & 0x200) w = b->f64 & 1;
                else w = c->f64 & 1;
                s1 = 0x300;
                if (w) s1 = 0xC00;
            }
        }
        if (SLOT_PTR(B, t->c)->f14 == a1) {
            B *x = SLOT_PTR(B, t->b);
            if (x->hA4 <= x->b2F9) {
                x->h8A |= 0x2000;
                return;
            }
        }
        if (!(a3 & 0x4000000)) {
            if (func_80130170(SLOT_PTR(B, t->b))) SLOT_PTR(B, t->b)->h8A |= 0x2000;
            if (a3 & 0x8000000) SLOT_PTR(B, t->b)->h8A |= 0x2000;
        }
        if (a2 != -1) {
            func_8012C474(SLOT_PTR(void, t->b), 0, D_8014D268[a2], s1, neg, 1);
        }
    }
}
