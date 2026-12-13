#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_80131BD0 */
extern void func_8012ECA0(void *a, void *b, void *c);
extern void func_80131BD0(void *a, void *b);
#endif
extern s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB824 and func_8012E294 */
extern s32 func_8012E294(s32);
extern void func_800EB824(void *a, void *b, void *c);
#endif

void func_800EBBB4(u8 *arg0);

void func_800EBB28(u8 *arg0, void *arg1, void *arg2, s32 arg3);

s32 func_800EBCA8(u8 *arg0);

void func_800EB7DC(u8 *arg0, void *arg1, u8 *arg2) {
    func_800EB824(arg0, arg1, arg2);
    *(u16 *)(arg0 + 0x88) |= 1;
    *(u16 *)(arg2 + 0x88) |= 1;
}
