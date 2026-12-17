#include "common.h"

#ifdef TARGET_PC
/* PC: bzero with the types of its definition (src/main/bzero.c; port.h renames it port_bzero); port_decls.h declares
 * func_800E77D8_ovl1. */
void bzero(void *, s32);
#else
s32 bzero(s32, s32);
s32 func_800E77D8_ovl1(s32, s32, s32);
#endif

/* func_800E78BC_ovl1 - name: packMoveValuesTo(values, packed)
 *
 * Clears 0xA8 bytes at packed and packs the 0xB0 values into them (packMoveValues).
 */
#ifdef TARGET_PC
/* PC: the values and the packed bytes are addresses, s32s on the N64 (port_decls.h). */
void func_800E78BC_ovl1(u16 *values, u8 *packed) {
    bzero(packed, 0xA8);
    func_800E77D8_ovl1(values, packed, 1);
}
#else
void func_800E78BC_ovl1(s32 arg0, s32 arg1) {
    bzero(arg1, 0xA8);
    func_800E77D8_ovl1(arg0, arg1, 1);
}
#endif
