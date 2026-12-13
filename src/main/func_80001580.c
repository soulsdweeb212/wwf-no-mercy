#include "common.h"

/* identical to func_800014AC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80062BA8[8];
extern s32 D_80046860[];
extern s16 D_80047062;
extern u8 *D_80046858;
extern s16 D_80047060;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(s32, s32, void *);
#endif
void func_8001C0F0(void *, s32, s32, f32);
void initIdentityMatrix4x4(void *);

/* Multiply matrix arg2 by arg1 into the D_80062BA8 scratch result; arg0 is
 * unused by this wrapper. */
void func_80001580(s32 arg0, s32 arg1, s32 arg2) {
    func_80001E08(arg2, arg1, D_80062BA8);
}



