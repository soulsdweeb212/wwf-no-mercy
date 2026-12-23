#include "common.h"

typedef struct { s16 id; s32 size; u8 data[1]; } File;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section): an Ovl5Resource * */
File *func_801084CC_ovl5(s16);
#endif

s32 func_80128750_ovl5(s16 arg0) {
    if (arg0 < 0) {
        return 0;
    }
    return func_801084CC_ovl5(arg0 + 0x4B79)->data[0];
}
