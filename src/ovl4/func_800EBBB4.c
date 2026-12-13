#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_80131BD0 */
extern void func_8012ECA0(void *a, void *b, void *c);
extern void func_80131BD0(void *a, void *b);
#endif
extern s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E294 */
extern s32 func_8012E294(s32);
#endif
typedef struct { f32 x, y, z; } Vec3;

void func_800EBBB4(u8 *arg0) {
    s32 v[3];
    func_8012ECA0(arg0 + 0xFC, arg0 + 0x120, v);
    v[1] = 0;
    func_80131BD0(arg0, v);
}


