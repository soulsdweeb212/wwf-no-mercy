#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150478 for a variable of its own; overlay 5's is D_80150478_ovl5. */
#define D_80150478 D_80150478_ovl5
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80119A60_ovl5 and func_801409D4_ovl5 */
s32 func_80119A60_ovl5(s32, s32 *, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150478_ovl5 */
extern s32 D_80150478;
#endif
extern s32 D_801504E0;

void func_8011A704_ovl5(void) {
    func_801409D4_ovl5(0, 0, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(0, 0x37, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0x38, 0, 0x80, 0, 0);
#ifdef TARGET_PC
    /* PC: D_80150478 is the s8 array of icon ids that func_80119A60_ovl5 reads (port_decls.h). */
    func_80119A60_ovl5(0, D_80150478, 0);
#else
    func_80119A60_ovl5(0, &D_80150478, 0);
#endif
    func_801409D4_ovl5(1, 0x3A, 0xF, 5, 0, 1);
    func_801409D4_ovl5(1, 0x32, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x33, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x35, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x36, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x34, 0xF, 5, 0, 0);
    func_801409D4_ovl5(1, 0x37, 0xF, 5, 0, 1);
    D_801504E0 = 4;
}
