#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern void *D_8015A6F0;
extern void *D_8016B8E8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern s32 func_800FCEB4(s32);
#endif

s32 func_800FAB0C(void) {
    if (F(D_8015A6F0, u16, 0x82) & 9) {
        if (F(D_8015A6F0, s32, 0x48) == 0x10 && F(D_8015A6F0, s16, 0x50) >= 0x1F) {
            if ((F(D_8016B8E8, u8, 0xEE) & 4) && (F(SLOT_PTR(void, F(D_8016B8E8, SLOT_OF(void), 0x2E4)), u16, 0x3C) & 0x800)) {
                func_800FCEB4(0x43);
                return 1;
            }
            if (F(SLOT_PTR(void, F(D_8016B8E8, SLOT_OF(void), 0x2E4)), s32, 0x38) & 0x20000) {
                func_800FCEB4(0x43);
                return 1;
            }
        }
    }
    return 0;
}
