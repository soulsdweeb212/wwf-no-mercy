#include "common.h"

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
