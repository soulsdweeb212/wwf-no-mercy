#include "common.h"

typedef struct {
    char pad0[5];
    s8 f5;
} Sub;
typedef struct {
    char pad0[0x14];
    s32 f14;
    char pad18[0xAA - 0x18];
    s16 fAA;
    char padAC[0xC8 - 0xAC];
    u16 fC8;
    char padCA[0xF3 - 0xCA];
    u8 fF3;
    char padF4[0x2E4 - 0xF4];
    SLOT_OF(s8) f2E4;
    char pad2E8[0x327 - 0x2E8];
    s8 f327;
    s8 f328;
} Ent2;
extern s8 D_801465B4[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(Ent2 *, int);
#endif
void func_8011CD60(Ent2 *, int, int);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Ent2 *a, Ent2 *b, Ent2 *c);
#endif

void func_8011CF14(Ent2 *e, int m);

typedef struct {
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
int func_8011D328(int a, s16 *p, s16 *q) {
    Ent *e = &D_80159990[a];
    int r;
    if (e->fEE & 4) {
        *p = 100;
        *q = e->fB0;
    } else {
        *p = e->fAE;
        if (*p >= 100) {
            *p = 99;
        } else if (*p <= 0 && !(e->fEE & 1)) {
            *p = 1;
        }
        *q = 0;
    }
    r = e->fEE & 0x10;
    return r != 0;
}
