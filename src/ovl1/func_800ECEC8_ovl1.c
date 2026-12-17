#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A5C_ovl1 (it takes an s32) */
s32 func_800D9A5C_ovl1(u8);
#endif
extern u8 D_800F8DBC[];

s32 func_800ECEC8_ovl1(s32 arg0) {
    return func_800D9A5C_ovl1(D_800F8DBC[arg0]) & 0xFF;
}
