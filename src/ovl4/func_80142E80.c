#include "common.h"

typedef struct In { char p0[0x24]; s16 f24; char p26[2]; u16 f28; } In;
typedef struct Obj { char p0[0x14]; s32 f14; char p18[0x3C - 0x18]; s32 f3C; char p40[0x84 - 0x40]; u16 f84; char p86[0x98 - 0x86]; u16 f98;
    char p9A[0x348 - 0x9A]; SLOT_OF(In) f348; char p34C[0x354 - 0x34C]; SLOT_OF(In) f354; } Obj;
typedef struct Arg { char p0[0x20]; u16 f20; u16 f22; char p24[0x2C - 0x24]; SLOT_OF(Obj) f2C; } Arg;
void func_80141880(Obj *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Obj *, s32);
#endif
s32 func_80142E80(Arg *arg0) {
    Obj *o = SLOT_PTR(Obj, arg0->f2C);
    In *in = SLOT_PTR(In, o->f348);
    u32 t;
    if (!(in->f28 & 0x20)) return 0;
    t = (u16)in->f24;
    if (t - 0x2E < 8) {
        if (o->f14 != 1) return 0;
        if (!(arg0->f22 & 2)) return 0;
        if (!(arg0->f20 & o->f98)) return 0;
        func_80141880(o, 0);
        func_800EB6D4(SLOT_PTR(void, arg0->f2C), 0x8C);
        if (SLOT_PTR(In, SLOT_PTR(Obj, arg0->f2C)->f348)->f24 >= 0x33) {
            SLOT_PTR(Obj, arg0->f2C)->f84 |= 4;
            SLOT_PTR(Obj, arg0->f2C)->f3C = 5;
        } else {
            SLOT_PTR(Obj, arg0->f2C)->f84 |= 2;
            SLOT_PTR(Obj, arg0->f2C)->f3C = 4;
        }
        return 1;
    }
    if (t - 0xBC < 8) {
        if (o->f14 != 1) return 0;
        if (!(arg0->f22 & 2)) return 0;
        if (!(arg0->f20 & o->f98)) return 0;
        func_80141880(o, 0);
        func_800EB6D4(SLOT_PTR(void, arg0->f2C), 0x8C);
        if (SLOT_PTR(In, SLOT_PTR(Obj, arg0->f2C)->f348)->f24 >= 0xC0) {
            SLOT_PTR(Obj, arg0->f2C)->f84 |= 0x10;
            SLOT_PTR(Obj, arg0->f2C)->f3C = 5;
        } else {
            SLOT_PTR(Obj, arg0->f2C)->f84 |= 8;
            SLOT_PTR(Obj, arg0->f2C)->f3C = 4;
        }
        return 1;
    }
    if ((o->f14 == 1 && (arg0->f22 & 2) && (arg0->f20 & o->f98)) || (SLOT_PTR(Obj, arg0->f2C)->f14 == 3 && (arg0->f20 & 2))) {
        SLOT_PTR(Obj, arg0->f2C)->f354 = SLOT_PTR(Obj, arg0->f2C)->f348;
        func_800EB6D4(SLOT_PTR(void, arg0->f2C), 0x8A);
        return 1;
    }
    return 0;
}
