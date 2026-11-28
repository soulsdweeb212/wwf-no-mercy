#include "common.h"

/* identical to func_80028B5C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u8 D_80038E4C[];

/* Index into the 16-entry hex digit table. */
u8 *func_80028B48(s32 arg0);

/* Recursive string copy (including the terminating NUL). */
u8 *func_80007F94(u8 *arg0, u8 *arg1) {
    *arg0 = *arg1;
    if (*arg1 == 0) {
        return arg0;
    }
    return func_80007F94(arg0 + 1, arg1 + 1);
}

/* Append arg1 at the end of arg0. */

/* Copy arg1 to arg0, dropping tag markers ('<' '>' '{' '}') and their contents. */
