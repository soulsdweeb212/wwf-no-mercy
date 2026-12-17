#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80062C20, an address (u8 *) */
extern s32 D_80062C20;
#endif
extern u64 D_80062CB0;
extern s16 D_80062CD0;
extern s16 D_80062FE4;

s32 func_80003F3C(void);
void func_8000423C(void);
void func_800043D0(void);
#ifdef TARGET_PC
/* PC: func_80004714 and func_800049E8 with the types of their definitions, which return an s16 (docs/port.md,
 * "Prototypes on PC"). */
s16 func_80004714(s16);
s16 func_800049E8(void);
#else
s32 func_80004714(s16);
s32 func_800049E8(void);
#endif

/* func_80004EE8 - name: flashSaveImage()
 *
 * Saves the save image to the flash, when one is open (D_80062C20): adds one to the save counter (the u64 at
 * D_80062CB0), writes every chunk (func_80004714 the first time, func_800049E8 after that, which keeps the pages that
 * did not change), and on failure tries again up to four times from the start of a new sector (func_80003F3C). If
 * all fail it goes back to the newest header on the flash (func_800043D0). Then it notes the chunks' pages again
 * (func_8000423C). Returns 0, or -1 when the save failed.
 */
s32 func_80004EE8(void) {
    s32 ret = -1;
    s16 i;
    u64 *counter;

    if (D_80062C20 != 0) {
        counter = &D_80062CB0;
        (*counter)++;
        if (D_80062CD0 == 0) {
            ret = func_80004714(D_80062FE4);
        } else {
            ret = func_800049E8();
        }
        if (ret == -1) {
            for (i = 0; i < 4; i++) {
                ret = func_80004714(func_80003F3C());
                if (ret == 0) {
                    break;
                }
            }
            if (ret == -1) {
                func_800043D0();
            }
        }
        func_8000423C();
    }
    return ret;
}
