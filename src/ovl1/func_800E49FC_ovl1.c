#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_80004C28 */
u8 *func_800007D4(s32);
void func_80004C28(u8 *, s32);
#endif
s32 func_80004DD8(void);
void func_8000B9B0(void);
void func_800E2C7C_ovl1(void);
void func_800E451C_ovl1(void);
void func_800E45A0_ovl1(void);
void func_800E49B0_ovl1(void);
void func_800E511C_ovl1(void);
extern u8 *D_800457B0;
extern u8 D_800457B4;
extern u8 *D_800F6134;
extern s32 D_80104BCC;
extern u8 *D_80104BD0;
extern u8 *D_80104BD4;

/* func_800E49FC_ovl1 - name: openSave()
 *
 * Allocates the save's heap block (0x9F40 bytes: the flash image at its start, D_80104BD0 the Controller Pak's image
 * at +0x7800, D_80104BD4 at +0x9B00), opens the flash save (func_80004C28, 0x7170 bytes) and loads it
 * (func_80004DD8). When the flash cannot be read it makes a new save (func_800E49B0_ovl1); when it was new it fills
 * the defaults (func_800E45A0_ovl1).
 */
void func_800E49FC_ovl1(void) {
    u8 *buf;
    s32 ret;

    D_80104BCC = 0;
    D_800457B4 = 0xFF;
    buf = func_800007D4(0x9F40);
    D_80104BD0 = buf + 0x7800;
    D_800457B0 = buf;
    D_800F6134 = buf;
    D_80104BD4 = buf + 0x9B00;
    func_8000B9B0();
    func_800E511C_ovl1();
    func_80004C28(D_800F6134, 0x7170);
    ret = func_80004DD8();
    func_800E2C7C_ovl1();
    func_800E451C_ovl1();
    if (ret == -1) {
        func_800E49B0_ovl1();
    } else if (ret == 1) {
        func_800E45A0_ovl1();
    }
}
