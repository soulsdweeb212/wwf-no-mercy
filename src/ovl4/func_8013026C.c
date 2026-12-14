#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_8012FFF0 */
s32 func_8012F848(void *, s32, s32);
s32 func_8012FFF0(void *);
#endif
s32 func_80130180(void *);
s32 func_801301F4(void *, s32);
#ifdef TARGET_PC
/* PC: D_8014DA98 names an address before the object at D_8014DAC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8014DAC0[];
#define D_8014DA98 ((s16 *)((uptr)D_8014DAC0 - 0x28))
#else
extern s16 D_8014DA98[];
#endif
void func_8013026C(u8 *arg0) {
    if (func_801301F4(arg0, 0) != 0) {
        *(u16 *)(arg0 + 0x88) |= 1;
        return;
    }
    func_8012FFF0(arg0);
    if (func_80130180(arg0) != 0) {
        func_8012F848(arg0, D_8014DA98[arg0[0x2EF]], 1);
    }
}
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_8012ECD4 */
s32 func_8012ECA0(void *, s32, void *);
f32 func_8012ECD4(void *);
#endif
f32 func_8012EEE4(void *, void *);
