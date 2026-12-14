#include "common.h"

typedef struct { char p0[0x3C]; s32 i; s32 j; char p1[0x82-0x44]; u16 fl; char p2[0x100-0x84]; float spd; } Obj;
typedef struct { char p[0x2C]; SLOT_OF(Obj) o; } Ent;
typedef struct { s32 v[45]; } Row;
#ifdef TARGET_PC
/* PC: D_8016AE24 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE24 ((Row *)(D_8016AE10 + 0x14))
#else
extern Row D_8016AE24[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012F848 */
extern void func_8012C928(Obj *, float, s32, s32);
extern void func_8012F848(Obj *, s32, s32);
#endif
extern s32 func_8012F660(Ent *, s32);

void func_8012ABD4(Ent *e) {
    SLOT_PTR(Obj, e->o)->fl &= ~8;
    D_8016AE24[SLOT_PTR(Obj, e->o)->i].v[SLOT_PTR(Obj, e->o)->j] = -1;
    func_8012C928(SLOT_PTR(void, e->o), 4.0f, 0, 2);
    func_8012F848(SLOT_PTR(void, e->o), 0x32A8, 6);
    if (func_8012F660(e, 0)) {
        if (SLOT_PTR(Obj, e->o)->fl & 1) SLOT_PTR(Obj, e->o)->spd = 90.0f;
        else SLOT_PTR(Obj, e->o)->spd = 0;
    }
}
