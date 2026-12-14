#include "common.h"

typedef struct { char p0[0x18]; s32 state; char p1[0x64]; u16 flags; char p2[0x4A]; s16 idx; char p3[0x50]; int sub; } Obj;
typedef struct { char p[0x2C]; SLOT_OF(Obj) o; } Par;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
extern int func_800EB6D4(Obj *, int);
extern int func_800EBA84(Obj *, int, int, int);
#endif
extern s16 func_8012EC28(void *);
extern int func_80131E08(void *, u16, int);
extern s32 D_8014D1D8[];
extern u16 D_8014D218[];

void func_8011F3A4(Par *arg0) {
    SLOT_PTR(Obj, arg0->o)->flags |= 1;
    switch (SLOT_PTR(Obj, arg0->o)->state) {
    case 0:
        SLOT_PTR(Obj, arg0->o)->idx = func_8012EC28((char *)SLOT_PTR(Obj, arg0->o) + 0x120);
        SLOT_PTR(Obj, arg0->o)->state++;
        break;
    case 1:
        func_800EBA84(SLOT_PTR(Obj, arg0->o), D_8014D1D8[SLOT_PTR(Obj, arg0->o)->idx], 0x155, 0);
        if ((u16)func_80131E08(arg0, D_8014D218[SLOT_PTR(Obj, arg0->o)->idx], 2)) {
            func_800EB6D4(SLOT_PTR(Obj, arg0->o), 0x6E);
        }
        break;
    }
}
