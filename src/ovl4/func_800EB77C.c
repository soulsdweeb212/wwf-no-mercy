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

void func_800EB77C(void *arg0, s32 arg1, void *arg2, s32 arg3) {
#ifdef TARGET_PC
    /* PC: the N64 call names three arguments, but func_800EB824 reads a fourth in a3, where this function's arg3 still
     * is (no instruction before the jal writes a3). The PC passes it. */
    func_800EB824(arg0, arg1, arg2, arg3);
#else
    func_800EB824(arg0, arg1, arg2);
#endif
    F(arg0, u16, 0x80) |= 1;
    F(arg2, u16, 0x80) |= 1;
    F(arg0, u16, 0x88) |= 2;
    F(arg2, u16, 0x88) |= 2;
}



