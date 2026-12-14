#include "common.h"

typedef struct { char p[0x20]; u32 flags; } Sub;
typedef struct { char p0[0xCC]; s16 idx; char p1[0x52]; char sub120[0x1F0]; SLOT_OF(Sub) s; } Obj;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C, func_8012EAC4 and func_80131BD0 */
extern void *func_8012EA9C(void *, void *);
extern void func_8012EAC4(void *, f32, f32 *);
extern void func_80131BD0(void *, f32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
extern f32 func_80131C40(void *, s32);
#endif
extern char D_8014D1A8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014D1D8 */
extern void *D_8014D1D8[];
#endif

void func_80129E30(Obj *arg0, void *arg1) {
    f32 sp[3];
    s32 a1 = 2;
    f32 f;

    if (SLOT_PTR(Sub, arg0->s)->flags & 0x10000) {
        a1 = 8;
    }
    f = func_80131C40(arg0, a1);
    if (SLOT_PTR(Sub, arg0->s)->flags & 0x1000) {
        func_8012EAC4(func_8012EA9C(arg0->sub120, D_8014D1A8 + arg0->idx * 12), f, sp);
    } else {
        func_8012EAC4(D_8014D1D8[arg0->idx], f, sp);
    }
    func_80131BD0(arg0, sp);
    func_80131BD0(arg1, sp);
}
