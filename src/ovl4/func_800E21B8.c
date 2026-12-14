#include "common.h"

#ifdef TARGET_PC /* on PC, w is the float that it is: func_80010FD4 takes an f32, and the N64 passes its bits */
typedef struct { f32 x, y, z, w; } V4;
#else
typedef struct { f32 x, y, z; s32 w; } V4;
#endif
#ifdef TARGET_PC /* on PC, port.h's SceneNode */
typedef SceneNode O;
#define sub local
#else
typedef struct { u8 pad[0x1C]; u8 sub[1]; } O;
#endif
s32 func_800147DC(f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FD4 */
void func_80010FD4(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(void *, s32, s32, s32);
#endif

void func_800E21B8(O *a, V4 *v) {
    if ((s16)func_800147DC(v->x, v->z) != 0) {
        v->y = 90.0f;
    } else {
        v->y = 0;
    }
    func_80010FD4(a->sub, v->w);
#ifdef TARGET_PC /* on PC, the floats themselves: func_80010FC4 takes f32 */
    func_80010FC4(a->sub, v->x, v->y, v->z);
#else
    func_80010FC4(a->sub, *(s32 *)&v->x, *(s32 *)&v->y, *(s32 *)&v->z);
#endif
}
