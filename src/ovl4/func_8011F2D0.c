#include "common.h"

typedef struct { char p0[0x18]; s32 state; char p1[0x08]; s32 a24; char p1b[0x58]; u16 flags; char p2[0x4A]; s16 idx; char p3[0x2E]; f32 fc; char p4[4]; f32 f104; } Obj;
typedef struct { char p[0x2C]; SLOT_OF(Obj) o; } Par;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
extern int func_800EB6D4(Obj *, int);
extern int func_800EBA84(Obj *, int, int, int);
#endif
extern void func_80141880(Obj *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E198 and func_8012ED34 */
extern s32 func_8012ED34(f32, f32);
extern s16 func_8012E198(s32);
#endif
extern int func_80131E08(void *, u16, int);
extern u16 D_8014D258[];

void func_8011F2D0(Par *arg0) {
    SLOT_PTR(Obj, arg0->o)->flags |= 1;
    switch (SLOT_PTR(Obj, arg0->o)->state) {
    case 0:
        func_80141880(SLOT_PTR(Obj, arg0->o), 0);
        SLOT_PTR(Obj, arg0->o)->idx = func_8012E198(func_8012ED34(SLOT_PTR(Obj, arg0->o)->fc, SLOT_PTR(Obj, arg0->o)->f104));
        SLOT_PTR(Obj, arg0->o)->state++;
        break;
    case 1:
        func_800EBA84(SLOT_PTR(Obj, arg0->o), SLOT_PTR(Obj, arg0->o)->a24, 0x155, 0x200);
        if ((u16)func_80131E08(arg0, D_8014D258[SLOT_PTR(Obj, arg0->o)->idx], 2)) {
            func_800EB6D4(SLOT_PTR(Obj, arg0->o), 0x6F);
        }
        break;
    }
}
