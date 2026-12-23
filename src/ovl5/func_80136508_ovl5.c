#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E3934_ovl1 */
u16 *func_800E3934_ovl1(void);
#endif

u8 func_80136508_ovl5(void) {
    u16 *ids = func_800E3934_ovl1();

    if ((ids[1] & 0xFFF) == 0xC00 || (ids[2] & 0xFFF) == 0xC00) {
        if (ids[0] != 0) {
            return 1;
        }
    }
    return 0;
}
