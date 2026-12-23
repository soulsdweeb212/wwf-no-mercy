#include "common.h"

typedef struct { s16 id; s32 size; u8 data[1]; } File;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section): an Ovl5Resource * */
File *func_801084CC_ovl5(s16);
#endif

s32 func_801286E0_ovl5(s16 *arg0) {
    s32 total = 0;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (arg0[i] >= 0) {
            total += func_801084CC_ovl5(arg0[i] + 0x4B79)->data[0];
        }
    }
    return total;
}
