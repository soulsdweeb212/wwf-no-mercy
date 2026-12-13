#include "common.h"

extern s32 D_80162A7C;
extern u16 D_8014DBD0[];
extern u16 D_8014DBD8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
extern void func_8012EE14(s32, s32, s32);
#endif

s32 func_80131BA0(void);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(s32 arg0, s32 arg1);
#endif

s32 func_80131DC8(s32 *arg0, s32 arg1) {
    s32 i = arg0[0x60 / 4];
    if (D_8014DBD0[i] & arg1) return 1;
    return (D_8014DBD8[i] & arg1) != 0 ? 2 : 0;
}
