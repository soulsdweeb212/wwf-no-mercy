#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 C calls func_80036AD0 without declaring it; this is its definition's type, with the text types this
 * file passes. */
s32 func_80036AD0(u8 *buf, char *fmt, ...);
#endif
u8 *func_8011B38C_ovl5(s32 arg0, u8 *arg1) {
    char *names[4] = { "\?\?", "\?\?\?", "!!!", "6'6\"" };

    if ((u32)arg0 < 36) {
        func_80036AD0(arg1, "%d'%d\"", arg0 / 12 + 5, arg0 % 12);
    } else if ((u32)(arg0 - 36) < 4) {
        func_80036AD0(arg1, names[arg0 - 36]);
    } else {
        func_80036AD0(arg1, "----", arg0);
    }
    return arg1;
}
