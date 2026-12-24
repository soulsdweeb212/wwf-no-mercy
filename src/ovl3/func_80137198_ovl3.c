#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(s32);
#endif
s32 func_8000AF08(s32);

/* func_80137198_ovl3 - name: countWrestlersWithFlag()
 *
 * How many of the wrestlers of rows 1 to 64 (func_8000AE38) func_8000AF08 answers non-zero for.
 */
s32 func_80137198_ovl3(void) {
    s32 i;
    s32 count;

    count = 0;
    i = 1;
    do {
        count += func_8000AF08(func_8000AE38(i)) != 0;
        i += 1;
    } while (i < 0x41);
    return count;
}
