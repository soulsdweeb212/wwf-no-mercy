#include "common.h"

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
void func_8011D05C();
#endif
void func_8011CD60();

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Ent2 *a, Ent2 *b, Ent2 *c);
#endif

void func_8011CF14(Ent2 *e, int m) {
    int lim;
    int v;
    switch (m) {
    case 0:
        e->fC8 = 0;
        break;
    case 1:
        if (e->fF3 & 2) {
            lim = 90;
            v = SLOT_PTR(s8, e->f2E4)[4];
        } else {
            lim = 60;
            v = SLOT_PTR(s8, e->f2E4)[3];
        }
        e->fC8++;
        if ((s16)e->fC8 >= lim) {
            e->fC8 = 0;
            func_8011CD60(e, v, 1);
        }
        break;
    }
}
