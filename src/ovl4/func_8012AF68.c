#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 state;
    u8 pad1C[0x20];
    s32 f3C;
    s32 f40;
    u8 pad44[0x3E];
    u16 f82;
    u8 pad84[0x1E];
    s16 fA2;
    u8 padA4[2];
    s16 fA6;
    u8 padA8[0x58];
    f32 f100;
    u8 pad104[0x20];
    f32 f124;
    u8 pad128[0x160];
    s32 f288;
    f32 f28C;
    s32 f290;
} Obj;
typedef struct {
    u8 pad[0x2C];
    SLOT_OF(Obj) obj;
} Ctl;
typedef struct { s32 v[45]; } Row;
#ifdef TARGET_PC
/* PC: D_8016AE24 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE24 ((Row *)(D_8016AE10 + 0x14))
#else
extern Row D_8016AE24[];
#endif
extern f64 D_80150F88, D_80150F90;
void func_800EB948(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(void *, f32, s32, s32);
#endif
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80131BD0 */
void func_8012F848(void *, s32, s32);
void func_80131BD0(void *, void *);
#endif
void func_80141D70(s32, s32, s32);

void func_8012AF68(Ctl *arg0) {
    Obj *o = SLOT_PTR(Obj, arg0->obj);
    f32 f;
    switch (o->state) {
    case 0:
        func_80141D70(o->f3C, 1, 0);
        func_8012F848(o, o->f14 == 0xB3 ? 0x32B3 : 0x32B8, 9);
        o->f82 &= 0xFFE7;
        D_8016AE24[o->f3C].v[o->f40] = -1;
        o->state++;
        break;
    case 1:
        if (o->fA2 == 1) {
            o->f288 = 0;
            o->f290 = 0;
            o->f28C = -20.0f;
            func_8012F848(o, o->fA6 + 1, 9);
            func_800EB948(o, 2);
        }
        break;
    case 2:
        func_8012C928(o, 4.0f, 0, 0xFFFFE);
        func_80131BD0(o, &o->f288);
        o->f28C = o->f28C + D_80150F88;
        f = 10.0f;
        if (o->f82 & 1) {
            f = 100.0f;
        }
        if (o->f124 <= f) {
            o->f100 = f - D_80150F90;
            func_8012F848(o, o->fA6 + 1, 1);
            func_800EB948(o, 3);
        }
        break;
    case 3:
        func_8012C928(o, 4.0f, 0, 0xFFFFE);
        func_8012F660(arg0, o->f14 == 0xB3 ? 0x25A : 0x25B);
        break;
    }
}
