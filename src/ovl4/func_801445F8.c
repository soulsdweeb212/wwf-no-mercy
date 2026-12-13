#include "common.h"

typedef struct { s32 v; u8 pad[0xB0]; } E14;
extern E14 D_8016AE14[];
extern u8 D_8014E0D8[][5];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80017780 */
void func_80017780(s16, u8);
#endif
u8 func_801445F8(u32 a, s32 b, s32 c) {
    u8 t;
    a &= -(a < 4);
    t = D_8014E0D8[D_8016AE14[b].v][c];
    func_80017780(a, t);
    return t;
}

extern s8 D_8014E0AC;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80144098 */
s32 func_80144098(void *, s32);
#endif
