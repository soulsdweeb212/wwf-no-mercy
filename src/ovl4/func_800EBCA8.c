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

void func_800EBBB4(u8 *arg0);

void func_800EBB28(u8 *arg0, void *arg1, void *arg2, s32 arg3);

#ifdef TARGET_PC
/* PC: the N64 function names one parameter, but func_8012E294 reads its second argument in a1, where the caller of this
 * function left its own second argument (no instruction before that jal writes a1). The PC takes it and passes it. */
s32 func_800EBCA8(u8 *arg0, s32 arg1) {
    s32 t;
    s32 v;
    t = func_8012E294(*(s32 *)(arg0 + 0x10C), arg1);
#else
s32 func_800EBCA8(u8 *arg0) {
    s32 t;
    s32 v;
    t = func_8012E294(*(s32 *)(arg0 + 0x10C));
#endif
    if (func_8012E0DC(t) > 0x600) {
        v = 2;
    } else if (func_8012E0DC(t) < 0x200) {
        v = 0;
    } else {
        v = (((s32)~t >> 31) & 3) | 1;
    }
    if (*(u16 *)(arg0 + 0x8A) & 1) {
        v = (v + 2) & 3;
    }
    return v;
}
