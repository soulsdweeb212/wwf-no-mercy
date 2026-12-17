#include "common.h"

extern u8 D_800477E8[];
extern u8 D_800477E4[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78();
#endif

s32 func_8000AF68(void);

/* func_8000AF08 - name: wrestlerPairValue(id)
 *
 * Looks up the row of wrestler id (func_8000AE78) in the byte pairs of D_800477E4 (row, value; ended by a row of 0)
 * and returns the pair's value plus 1, or 0 when the row is not there.
 *
 * Worth knowing:
 *   - Its C calls func_8000AE78 with no argument: id reaches it unchanged in a0.
 *   - D_800477E4 holds four zero bytes in the ROM, and no code names it but this function, so the list is empty and
 *     the answer 0 (inferred: unless something writes it through another address).
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameter: its caller's a0, an id, reaches func_8000AE78 unchanged (no instruction
 * before the jal writes a0). The PC takes it and passes it on. */
s32 func_8000AF08(s32 id) {
    s32 c = func_8000AE78(id);
    s32 i;
    for (i = 0; D_800477E4[i * 2] != 0; i++) {
        if (c == D_800477E4[i * 2]) {
            return D_800477E4[i * 2 + 1] + 1;
        }
    }
    return 0;
}
#else
s32 func_8000AF08(void) {
    s32 c = func_8000AE78();
    s32 i;
    for (i = 0; D_800477E4[i * 2] != 0; i++) {
        if (c == D_800477E4[i * 2]) return D_800477E4[i * 2 + 1] + 1;
    }
    return 0;
}
#endif
