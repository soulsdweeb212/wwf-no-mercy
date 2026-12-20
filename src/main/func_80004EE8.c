#include "common.h"

extern s32 D_80062C20;
extern u64 D_80062CB0;
extern s16 D_80062CD0;
extern s16 D_80062FE4;

s32 func_80003F3C(void);
void func_8000423C(void);
void func_800043D0(void);
s32 func_80004714(s16);
s32 func_800049E8(void);

/* func_80004EE8 - name: flashSaveImage()
 *
 * Saves the save image to the flash, when one is open (D_80062C20): adds one to the save counter (the u64 at
 * D_80062CB0), writes every chunk (func_80004714 the first time, func_800049E8 after that, which keeps the pages that
 * did not change), and on failure tries again up to four times from the start of a new sector (func_80003F3C). If
 * all fail it goes back to the newest header on the flash (func_800043D0). Then it notes the chunks' pages again
 * (func_8000423C). Returns 0, or -1 when the save failed.
 *
 * Worth knowing:
 *   - The counter is a u64: the code adds one to the low word and carries into the high one.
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
