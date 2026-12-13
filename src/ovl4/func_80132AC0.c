#include "common.h"

typedef struct { u16 a[10]; u16 b[10]; u16 c; u16 d; u16 pad[3]; u16 e; u16 f; u16 g; } S38;
extern S38 D_80159518[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
s32 func_8012E040();
#endif
void func_80132E24();

void func_80132A48(s32 i);

void func_80132AC0(s32 i) {
    D_80159518[i].a[1] = 0;
    D_80159518[i].b[1] = 0;
}

