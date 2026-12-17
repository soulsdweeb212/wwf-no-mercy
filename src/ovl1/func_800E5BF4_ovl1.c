#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80005390, which takes the buffer as a u8 *. D_80104BD4 holds an address (see
 * func_800E5AF8_ovl1), an s32 on the N64. The N64 function is defined void, but func_80005390's result stays in v0
 * (nothing after the jal writes it), and overlay 5's func_801352A4_ovl5 reads it. The PC returns it. */
extern u8 *D_80104BD4;

s32 func_800E5BF4_ovl1(void) {
    u8 *buffer = D_80104BD4 + 0x20;
    s32 result = func_80005390(0, buffer, 0xA020, 0x20);

    return result;
}
#else
s32 func_80005390(s32, s32, s32, s32);
extern s32 D_80104BD4;

/* func_800E5BF4_ovl1 - name: gbPakWriteHeader()
 *
 * Writes 0x20 bytes from D_80104BD4 + 0x20 to the Game Boy cartridge in the Transfer Pak of controller port 0, at
 * cartridge address 0xA020 (func_80005390), and gives its result.
 *
 * Worth knowing:
 *   - Defined void on the N64; overlay 5's func_801352A4_ovl5 reads func_80005390's result, left in v0.
 *   - func_80005390 writes to the Game Boy cartridge in the Transfer Pak; that it writes the 0x20 bytes after the
 *     signature that func_800E5B04_ovl1 checks is inferred.
 */
void func_800E5BF4_ovl1(void) {
    func_80005390(0, D_80104BD4 + 0x20, 0xA020, 0x20);
}
#endif
