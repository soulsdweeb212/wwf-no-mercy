#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80004C28 */
s32 func_80004C28(s32, s32);
#endif
s32 func_80004CE4();
s32 func_80004EE8();
s32 func_8000B9B0();
s32 func_800E45A0_ovl1();
#ifdef TARGET_PC
/* PC: D_800457B0 and D_800F6134 hold the address of the heap block whose start is the flash save image
 * (func_800E49FC_ovl1), s32s on the N64. */
extern u8 *D_800457B0;
extern u8 *D_800F6134;
#else
extern s32 D_800457B0;
extern s32 D_800F6134;
#endif

/* func_800E49B0_ovl1 - name: makeNewSave()
 *
 * Makes the flash new (func_80004CE4), opens it again with the save image (func_80004C28), fills the image with the
 * defaults (func_800E45A0_ovl1) and saves it (func_80004EE8).
 */
void func_800E49B0_ovl1(void) {
    func_80004CE4();
    D_800F6134 = D_800457B0;
    func_80004C28(D_800457B0, 0x7170);
    func_8000B9B0();
    func_800E45A0_ovl1();
    func_80004EE8();
}
