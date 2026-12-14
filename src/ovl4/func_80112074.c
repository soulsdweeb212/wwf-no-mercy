#include "common.h"

typedef struct SD {
    char pad0[0xA];
    s8 unkA[5];
    s8 unkF[7];
    s8 unk16;
} SD;
typedef struct SE {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x74];
    u16 unk8C;
    char pad8E[0x1E];
    s16 unkAC;
    s16 unkAE;
    char padB0[0x37];
    s8 unkE7;
    char padE8[6];
    u8 unkEE;
    char padEF[0x1D5];
    f32 unk2C4[8];
    SLOT_OF(SD) unk2E4;
    char pad2E8[0x36];
    s16 unk31E;
    char pad320[6];
    s8 unk326;
    char pad327[4];
    s8 unk32B;
    s8 unk32C;
    char pad32D[5];
    s8 unk332[9];
    s8 unk33B;
    s16 unk33C;
    char pad33E[2];
    s32 unk340;
} SE;
extern f32 D_801461C0[][3];
extern f64 D_80150920;
extern f64 D_80150928;
extern f64 D_80150930;
f32 func_8011CC80(SE *, s32);
void func_8011CD60(SE *, s32, s32);
void func_80111F90(SE *, s32, s32);
void func_8011CCAC(SE *, s32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(SE *, SE *, SE *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
void func_8011D100(SE *, s32);
#endif

#ifdef TARGET_PC
s32 func_80112074(void *arg0, void *arg1) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    SE *o = arg0;
    SE *e = arg1;
#else
s32 func_80112074(SE *o, SE *e) {
#endif
    s32 st[3];
    s32 v;
    s32 t;
    s32 u;
    s32 sum;
    s32 i;
    s32 n;
    s32 k;
    f32 f;

    e->unk8C &= 0xBFFF;
    if (e->unk33C != 0 && e->unk31E == e->unk33C) {
        v = e->unk33B;
        e->unk8C |= 0x4000;
    } else {
        v = e->unk326;
    }
    t = e->unk32B;
    u = e->unk32C;
    st[0] = (func_8011CC80(o, t) + D_80150920) * v * D_80150928;
    st[1] = (SLOT_PTR(SD, o->unk2E4)->unkA[t] - SLOT_PTR(SD, e->unk2E4)->unkF[u]) * v / 10;
    if (v != 0) {
        st[2] = (o->unkAE - e->unkAE) / 20;
    } else {
        st[2] = 0;
    }
    sum = 0;
    for (i = 0; i < 3; i++) {
        if (st[i] < 0) {
            st[i] = 0;
        }
        sum += st[i];
    }
    if (o->unkEE & 4) {
        sum = sum * D_80150930;
    }
    switch (e->unk14) {
    case 0x45:
    case 0x49:
    case 0x4B:
        n = 1;
        break;
    default:
        n = 0;
        break;
    }
    if (e->unk340 & 0x8000000) {
        n = 2;
    }
    func_8011CD60(e, -sum, n);
    func_80111F90(e, sum, n);
    if (!(e->unk340 & 0x8000000)) {
        k = sum / 4;
        if (k <= 0) {
            if (v != 0) {
                k = 1;
            }
        }
        e->unkAC -= k;
        if (e->unkAC < 0x41) {
            e->unkAC = 0x40;
        }
    }
    for (i = 0; i < 5; i++) {
        f = e->unk332[i];
        if (e->unk14 == 0x49 && f != 0.0) {
            f += D_801461C0[SLOT_PTR(SD, o->unk2E4)->unk16][SLOT_PTR(SD, e->unk2E4)->unk16];
        }
        func_8011CCAC(e, i, -f);
    }
    if (u != 4) {
        f = 50.0f;
        for (i = 0; i < 4; i++) {
            if (e->unk2C4[i] <= f) {
                f = e->unk2C4[i];
            }
        }
        if (e->unk2C4[u] <= f) {
            e->unkE7 = u;
        }
    }
    func_8011CF9C(o, e, e);
    func_8011D100(e, 3);
    o->unkEE |= 0x10;
    k = e->unkEE;
    k |= 0x10;
    e->unkEE = k;
    return sum;
}
