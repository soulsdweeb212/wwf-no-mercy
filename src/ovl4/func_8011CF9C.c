#include "common.h"

typedef struct Ent2_8011CF9C {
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
void func_8011D05C();
#endif
void func_8011CD60();

void func_8011CF9C(Ent2 *a, Ent2 *b, Ent2 *c) {
    int v = c->f327;
    int w;
    if (a->f14 != 0x49 && a->fAA < 0x31) {
        v += 3;
    }
    if (a->fF3 & 2) {
        v += D_801465B4[SLOT_PTR(s8, a->f2E4)[5]];
        v = v & ~v >> 31;
    }
    func_8011D05C(a, v);
    w = c->f328;
    if (b->fF3 & 2) {
        w += D_801465B4[SLOT_PTR(s8, b->f2E4)[5]];
    }
    func_8011D05C(b, w);
}

