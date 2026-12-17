#include "common.h"

#ifdef TARGET_PC
/* PC: bcopy with the types of its definition (src/main/bcopy.c; port.h renames it port_bcopy). */
void *bcopy(const void *, void *, s32);
#else
s32 bcopy(s32, s32, s32);
#endif

/* func_800E2AC0_ovl1 - name: packWrestler(packed, wrestler)
 *
 * Copies a wrestler's 216-byte record into the save image (unpackWrestler, func_800E2A7C_ovl1, the other way).
 */
#ifdef TARGET_PC
/* PC: the two places are addresses, s32s on the N64; port_decls.h declares them void *, because each caller passes
 * a record of its own. */
void func_800E2AC0_ovl1(void *packed, void *record) {
    u8 *to = packed;
    u8 *from = record;

    bcopy(from, to, 0xB8);
    bcopy(from + 0xB8, to + 0xB8, 0x20);
}
#else
void func_800E2AC0_ovl1(s32 arg0, s32 arg1) {
    bcopy(arg1, arg0, 0xB8);
    bcopy(arg1 + 0xB8, arg0 + 0xB8, 0x20);
}
#endif
