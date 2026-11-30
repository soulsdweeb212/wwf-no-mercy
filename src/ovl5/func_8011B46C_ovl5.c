#include "common.h"

typedef struct {
    char *s[4];
} Names;

extern Names D_8014CA30;   /* the last entry is "400lbs", the first three strings are shared with func_8011B38C_ovl5 */

u8 *func_8011B46C_ovl5(s32 arg0, u8 *arg1) {
    Names names = D_8014CA30;

    if ((u32)arg0 < 500) {
        func_80036AD0(arg1, "%dlbs", arg0 + 100);
    } else if ((u32)(arg0 - 500) < 4) {
        func_80036AD0(arg1, names.s[arg0 - 500]);
    } else {
        func_80036AD0(arg1, "-----", arg0);
    }
    return arg1;
}
