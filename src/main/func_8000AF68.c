#include "common.h"

extern u8 D_800477E8[];
extern u8 D_800477E4[];
s32 func_8000AE78();

/* func_8000AF68 - name: wrestlerRowIndex(id)
 *
 * The place (from 1) of wrestler id's row (func_8000AE78) in the list D_800477E8, or 0 when it is not there. The list
 * holds the rows 0x41 to 0x52 and ends with a 0.
 *
 * Worth knowing:
 *   - Its C calls func_8000AE78 with no argument: id reaches it unchanged in a0.
 */
s32 func_8000AF68(void) {
    s32 c = func_8000AE78();
    s32 i;
    for (i = 0; D_800477E8[i] != 0; i++) {
        if (c == D_800477E8[i]) return i + 1;
    }
    return 0;
}

