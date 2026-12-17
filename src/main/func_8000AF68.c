#include "common.h"

extern u8 D_800477E8[];
extern u8 D_800477E4[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78();
#endif

/* func_8000AF68 - name: wrestlerRowIndex(id)
 *
 * The place (from 1) of wrestler id's row (func_8000AE78) in the list D_800477E8, or 0 when it is not there. The list
 * holds the rows 0x41 to 0x52 and ends with a 0.
 *
 * Worth knowing:
 *   - Its C calls func_8000AE78 with no argument: id reaches it unchanged in a0.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameter: its caller's a0, an id, reaches func_8000AE78 unchanged (no instruction
 * before the jal writes a0). The PC takes it and passes it on. */
s32 func_8000AF68(s32 id) {
    s32 c = func_8000AE78(id);
    s32 i;
    for (i = 0; D_800477E8[i] != 0; i++) {
        if (c == D_800477E8[i]) {
            return i + 1;
        }
    }
    return 0;
}
#else
s32 func_8000AF68(void) {
    s32 c = func_8000AE78();
    s32 i;
    for (i = 0; D_800477E8[i] != 0; i++) {
        if (c == D_800477E8[i]) return i + 1;
    }
    return 0;
}

#endif
