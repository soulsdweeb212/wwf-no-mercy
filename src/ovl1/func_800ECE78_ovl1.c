#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E3934_ovl1 and func_800ECDCC_ovl1 */
u16 *func_800E3934_ovl1(void);
u32 func_800ECDCC_ovl1(u16);
#endif

/* func_800ECE78_ovl1 - name: savedRunRow()
 *
 * The row (0 to 6) of the run kept in the save (from the first u16 of func_800E3934_ovl1's block, its current match,
 * through func_800ECDCC_ovl1), or -1 when none is kept (the match is 0) or the row is 7 or more.
 *
 * Worth knowing:
 *   - func_800E3934_ovl1 returns an address in an s32.
 */
s32 func_800ECE78_ovl1(void) {
#ifdef TARGET_PC
    /* PC: func_800E3934_ovl1 returns void * (port_decls.h); the record it points to starts with this 16-bit value. The
     * record lies in the save image, which keeps the N64's byte order (see func_800E451C_ovl1), so
     * the value is read big-endian. */
    u16 *record = func_800E3934_ovl1();
    u16 v = READ_BE16(record);
#else
    u16 v = *func_800E3934_ovl1();
#endif
    s32 r;

    if (v == 0) {
        return -1;
    }
    r = (func_800ECDCC_ovl1(v) >> 4) & 0xF;
    if (r >= 7) {
        return -1;
    }
    return r;
}
