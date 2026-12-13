#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D3F8 */
s32 func_8000D3F8(s32 *, s32 *);
#endif
extern s32 D_800771D0;
extern s32 D_80077C20;
extern s32 D_80077EC0;

void func_8001EF40(void) {
    s32 *obj;
    s32 *man;
    unsigned i;

    if (D_80077EC0) {
        register i = 0;
        register obj = &D_80077C20;
        register man = &D_800771D0;
        do {
            func_8000D3F8(man, obj);
            obj += 0x34;
            i += 1;
            man += 0xDC;
        } while (0xCU > i);
    }
}
