#include "common.h"

#ifdef TARGET_PC
/* PC: D_80104BD4 holds an address (func_800E49FC_ovl1 sets it to a place in a buffer, func_800E5B04_ovl1 reads it as
 * u8 *), and this function returns it: pointers, s32s on the N64. */
extern u8 *D_80104BD4;

u8 *func_800E5AF8_ovl1(void) {
    return D_80104BD4;
}
#else
extern s32 D_80104BD4;

/* func_800E5AF8_ovl1 - name: gbPakBuffer()
 *
 * The address in D_80104BD4: 0x9B00 into the buffer that func_800E49FC_ovl1 allocates (0x9F40 bytes), where the
 * game keeps what it reads from the Game Boy cartridge in the Transfer Pak.
 *
 * Worth knowing:
 *   - func_800E5B04_ovl1 reads 0x440 bytes there with func_80005248 and compares its first 0x20 bytes with
 *     D_801032D4; overlay 5 reads it (func_80106FFC_ovl5, func_80131848_ovl5). func_80005248 reads the Game Boy
 *     cartridge in the Transfer Pak; the buffer's use as a header is inferred.
 */
s32 func_800E5AF8_ovl1(void) {
    return D_80104BD4;
}
#endif
