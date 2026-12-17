#include "common.h"

void bcopy(void *, void *, s32);

/* func_800E2A7C_ovl1 - name: unpackWrestler(packed, wrestler)
 *
 * Copies a wrestler's 216-byte record (func_8000B560's) out of the save image: 0xB8 bytes, then 0x20 more.
 */
#ifdef TARGET_PC
/* PC: port_decls.h declares the two places void *, because each caller passes a record of its own. */
void func_800E2A7C_ovl1(void *packed, void *record) {
    u8 *from = packed;
    u8 *to = record;

    bcopy(from, to, 0xB8);
    bcopy(from + 0xB8, to + 0xB8, 0x20);
}
#else
void func_800E2A7C_ovl1(u8 *arg0, u8 *arg1) {
    bcopy(arg0, arg1, 0xB8);
    bcopy(arg0 + 0xB8, arg1 + 0xB8, 0x20);
}
#endif
