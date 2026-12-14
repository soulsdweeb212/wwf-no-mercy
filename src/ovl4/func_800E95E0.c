#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB824 and func_8012C928 */
extern void func_800EB824(void *a, s32 b, void *c);
extern s32 func_8012C928(void *, f32, s32, s32);
#endif
extern s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8, func_8012CA7C, func_8012F848 and func_80130878 */
extern s32 func_8012F848(void *, s32, s32);
extern s32 func_801128C8(void *, s32);
extern s32 func_8012CA7C(void *, void *, s32, s32);
extern s32 func_80130878(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
extern void func_800EC990(void *, void *, s32);
#endif
extern void func_800EB77C(void *, s32, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
extern void func_800EE1E4(void *);
#endif

void func_800EB77C(void *arg0, s32 arg1, void *arg2, s32 arg3);

void func_800E9F90(void *arg0);

s32 func_800ED518(u8 *arg0, u8 *arg1);

void func_800E95E0(void *arg0) {
    func_8012CA7C(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x30)), 0, 0);
    if (F(SLOT_PTR(u8, F(arg0, SLOT_OF(u8), 0x30)), u8, 0xF0) & 1) {
        func_8012F848(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), func_80130878(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), 0), 1);
        func_800EC990(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x30)), 1);
        func_800EB77C(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), 0x5D, SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x30)), 0x5E);
    }
    func_800EE1E4(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)));
    func_8012F660(arg0, 0x1A00);
}
