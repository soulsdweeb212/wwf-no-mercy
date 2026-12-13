#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94, func_800063BC and func_8013CBAC */
s32 func_80003C94(void *, s32, void *);
s32 func_800063BC(void *, ...);
s32 func_8013CBAC(s32, void *, s32);
#endif
extern u8 D_8009FE70[];

void func_8013CAE4(s32 arg0, s32 arg1);

#ifdef TARGET_PC
/* PC: every caller passes a second argument, the address of a packed record, which the N64 function does not name: it
 * stays in a1, which nothing writes before the jal, and func_800063BC reads the record there. The PC takes it and
 * passes it on. */
void func_8013CB38(s32 arg0, void *arg1) {
    func_800063BC(D_8009FE70 + 8 + (arg0 << 6), arg1);
}
#else
void func_8013CB38(s32 arg0) {
    func_800063BC(D_8009FE70 + 8 + (arg0 << 6));
}
#endif

