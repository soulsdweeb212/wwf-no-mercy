#include "common.h"

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E77D8_ovl1 */
void func_800E77D8_ovl1(void *, s32, s32);
#endif

/* func_800E7904_ovl1 - name: unpackMoveValuesFrom(values, packed)
 *
 * Clears the 0x160 bytes at values and unpacks the 0xB0 values from packed (packMoveValues).
 */
#ifdef TARGET_PC
/* PC: the packed bytes are an address, an s32 on the N64 (port_decls.h). */
void func_800E7904_ovl1(u16 *values, u8 *packed) {
    bzero(values, 0x160);
    func_800E77D8_ovl1(values, packed, 0);
}
#else
void func_800E7904_ovl1(void *arg0, s32 arg1) {
    bzero(arg0, 0x160);
    func_800E77D8_ovl1(arg0, arg1, 0);
}
#endif
