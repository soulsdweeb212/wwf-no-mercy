#include "common.h"

typedef struct { f32 x, y, z; s32 w; } V4;
s32 func_800147DC(f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FD4 */
void func_80010FD4(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(void *, s32, s32, s32);
#endif

void func_800E21B8(u8 *a, V4 *v);

typedef struct { f32 x, y, z; u8 pad[0xB24 - 12]; } T;
#ifdef TARGET_PC
/* PC: D_800A1200 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1200 ((T *)(D_800A1130 + 0xD0))
#else
extern T D_800A1200[];
#endif

void func_800E2230(V4 *o, s32 i) {
    o->x = -D_800A1200[i].x;
    o->y = D_800A1200[i].y;
    o->z = D_800A1200[i].z;
}

extern f64 D_8014E268;
extern f64 D_8014E270;

