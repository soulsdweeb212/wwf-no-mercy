#include "common.h"

typedef struct {
    char p0[0x18]; int st; char p1c[0x5C]; int f78; char p7c[6]; u16 h82; u16 h84; char p86[4]; u16 h8A; char p8c[0x74]; int f100;
} B;
typedef struct { char p0[0x2C]; SLOT_OF(B) b; SLOT_OF(char) o; } T;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 */
extern void func_8012C9B0(void *, void *, int, float, int, int);
#endif
extern int func_8012F660();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848();
#endif

void func_8011B934(T *t) {
    B *b = SLOT_PTR(B, t->b);
    switch (b->st) {
    case 0: {
        u16 v = b->h84;
        if (v & 0x2B1) b->h82 = 4;
        else if (v & 2) b->h82 = 1;
        else if (v & 4) b->h82 = 0x40;
        else if (v & 8) b->h82 = 0x80;
        else if (v & 0x40) b->h82 = 0x100;
        else if (v & 0x100) b->h82 = 0x200;
        func_8012F848(SLOT_PTR(B, t->b), *(short *)(SLOT_PTR(char, t->o) + 0xA6) + 1, 2);
        SLOT_PTR(B, t->b)->st++;
        break;
    }
    case 1: {
        int a1;
        float f = 4.0f;
        b->h82 |= 0x1000;
        if (SLOT_PTR(B, t->b)->h84 & 0x3FC) f = 12.0f;
        func_8012C9B0(SLOT_PTR(void, t->b), SLOT_PTR(void, t->o), 0, f, 0, 0xFFFFE);
        if (SLOT_PTR(B, t->b)->h84 & 0x2B1) {
            a1 = (-((SLOT_PTR(B, t->b)->f78 & 4) == 0) & 0xA5F) | 0xA53;
        } else {
            a1 = 0xA60;
            if (SLOT_PTR(B, t->b)->f78 & 4) a1 = 0xA54;
        }
        if (func_8012F660(t, a1)) {
            if (SLOT_PTR(B, t->b)->h8A & 0x8000) {
                SLOT_PTR(B, t->b)->h8A &= 0x7FFF;
                SLOT_PTR(B, t->b)->h82 = 4;
                SLOT_PTR(B, t->b)->f100 = 0;
            }
        }
        break;
    }
    }
}
