#include "common.h"

typedef struct { char p0[0x78]; int f78; char p7c[0x90]; int f10C; char p110[0x10]; char f120[1]; } B;
typedef struct { char p0[0xCC]; short hCC; } O;
typedef struct T_8011B168 { char p0[0x24]; u16 h24; char p26[6]; SLOT_OF(B) b; SLOT_OF(O) o; } T;
extern int D_8014D238[];
extern char D_8014D1A8[];
#ifdef TARGET_PC
extern int func_8012E0DC(int);
#else
extern int func_8012E0DC();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C, func_8012E294, func_8012EA9C and func_80132F28 */
extern int func_8012E13C();
extern int func_8012E294();
extern int func_8012EA9C();
extern int func_80132F28();
#endif

#ifdef TARGET_PC
int func_8011B168(void *arg0) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    T *t = arg0;
#else
int func_8011B168(T *t) {
#endif
    int r, s1, s2, s4, s6, v, tmp;
    int *p;
    s2 = 0x800;
    if (SLOT_PTR(B, t->b)->f78 & 0x100) {
        r = (((SLOT_PTR(O, t->o)->hCC + 2) & 3) * 2) + 1;
    } else {
        s1 = 0;
        p = D_8014D238;
        do {
            v = func_8012E0DC(func_8012E294(func_8012E13C(SLOT_PTR(B, t->b)->f10C, 0x800), *p));
            if (v < s2) {
                s2 = v;
                s4 = s1;
            }
            s1 += 2;
            p += 2;
        } while (s1 < 8);
        s2 = 0x800;
        s1 = 1;
        do {
            tmp = func_8012E13C(SLOT_PTR(B, t->b)->f10C, 0x800);
            v = func_8012E0DC(func_8012E294(tmp, func_8012EA9C(SLOT_PTR(B, t->b)->f120, D_8014D1A8 + (s1 / 2) * 12)));
            if (v < s2) {
                s2 = v;
                s6 = s1;
            }
            s1 += 2;
        } while (s1 < 8);
        r = func_80132F28(t->h24);
        if (r != 0) r = r - 1;
        else r = s4;
    }
    if (func_8012E0DC(func_8012E294(D_8014D238[r], SLOT_PTR(B, t->b)->f10C)) < 0x300) {
        if (r & 1) r = s6;
        else r = s4;
    }
    return r;
}
