#include "common.h"

extern s32 D_80106128;

/* func_800E6DDC_ovl1 - name: menuWrestlerLooks(index)
 *
 * The address of menu wrestler index's 0x3F look slots (+0x2AF of his record of 0x318 bytes at D_80106128).
 *
 * Worth knowing:
 *   - Overlay 3's files call it (func_801405C8_ovl3 and others copy 0x3F bytes there); on the N64 the address comes
 *     back in an s32.
 */
s32 func_800E6DDC_ovl1(s32 arg0) {
    return D_80106128 + (arg0 * 0x318) + 0x2AF;
}
