#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E3934_ovl1 */
u16 *func_800E3934_ovl1(void);
#endif

#ifdef TARGET_PC
/* PC: the block lies in the save image, which keeps the N64's byte order (func_800ECFFC_ovl1 writes these 16-bit
 * numbers with WRITE_BE16), so they are read with READ_BE16. */
u8 func_80136508_ovl5(void) {
    u16 *ids = func_800E3934_ovl1();
    u16 savedMatch = READ_BE16(&ids[0]);
    u16 firstCode = READ_BE16(&ids[1]);
    u16 secondCode = READ_BE16(&ids[2]);

    if ((firstCode & 0xFFF) == 0xC00 || (secondCode & 0xFFF) == 0xC00) {
        if (savedMatch != 0) {
            return 1;
        }
    }
    return 0;
}
#else
u8 func_80136508_ovl5(void) {
    u16 *ids = func_800E3934_ovl1();

    if ((ids[1] & 0xFFF) == 0xC00 || (ids[2] & 0xFFF) == 0xC00) {
        if (ids[0] != 0) {
            return 1;
        }
    }
    return 0;
}
#endif
