#include "common.h"

typedef struct Ent_8011D05C {
    char pad0[130];
    u16 f82;
    char pad84[42];
    s16 fAE;
    s16 fB0;
    char padB2[55];
    u8 fE9;
    char padEA[4];
    u8 fEE;
    char padEF[617];
} Ent;
extern Ent D_80159990[];

int func_8011D3C0(int a);

int func_8011D328(int a, s16 *p, s16 *q);

#ifdef TARGET_PC
void func_8011D05C(void *arg0, int d) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    Ent *e = arg0;
#else
void func_8011D05C(Ent *e, int d) {
#endif
    int m = (-((e->f82 & 0x400) == 0) & 7) | 5;
    if (!(e->fEE & m)) {
        e->fAE += d;
        if (e->fAE >= 100) {
            if (e->fE9 & 1) {
                e->fAE = 99;
            } else {
                e->fAE = 100;
                e->fB0 = 600;
                e->fEE |= 2;
            }
        }
        if (e->fAE <= 0) {
            e->fAE = 0;
            e->fB0 = 300;
            e->fEE |= 1;
        }
    }
}
