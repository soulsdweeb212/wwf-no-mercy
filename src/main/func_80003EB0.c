#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003E90 */
s16 func_80003E90(s16);
#endif

/* func_80003EB0 - name: flashSectorsAhead(from, to)
 *
 * How many sectors the page `to` lies ahead of the page `from`, counting round the flash's 8 sectors: the sector of
 * to minus the sector of from, plus 8 when that is negative (0 to 7).
 *
 * Terms:
 *   sector   0x80 pages of the flash chip, which it erases at once; func_80003E90 gives a page's sector.
 */
s16 func_80003EB0(s16 arg0, s16 arg1) {
    s16 a;
    s16 b;

    a = func_80003E90(arg0);
    b = func_80003E90(arg1);
    if (b < a) {
        b += 8;
    }
    return (s16) (b - a);
}
