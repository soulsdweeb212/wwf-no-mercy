#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 and func_800063BC */
s32 func_80003C94(void *, s32, void *);
s32 func_800063BC(void *, ...);
#endif
extern u8 D_8009FE70[];

void func_8013CAF0(s32 arg0, s32 arg1) {
    u8 sp10[256];
#ifdef TARGET_PC /* on PC, func_80003C94 returns its descriptor, which nothing here reads */
    func_80003C94(arg1 & 0xFFFF, sp10);
    func_800063BC(D_8009FE70 + 8 + (arg0 << 6), sp10);
#else
    u8 sp110[16];
    func_80003C94(sp110, arg1 & 0xFFFF, sp10);
    func_800063BC(D_8009FE70 + 8 + (arg0 << 6), sp10);
#endif
}
