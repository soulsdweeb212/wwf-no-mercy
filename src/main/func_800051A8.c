#include "common.h"

s32 bzero(s32 *, s32);
s32 func_80039010(s32 *, s32, s32, s32 *, s32);
extern s32 D_80063270;
extern s32 D_80063330;
extern s8 D_8006334F;

/* func_800051A8 - name: gbCartSelectRam()
 *
 * Gets the Game Boy cartridge's RAM ready: writes 0x20 bytes ending in 0 to cartridge address 0x4000, and when that
 * worked, 0x20 bytes ending in 0xA to address 0. Returns the result of the last write (osGbpakReadWrite): 0 when it
 * worked.
 *
 * Worth knowing:
 *   - The byte written is the last of the buffer D_80063330 (D_8006334F). On a Game Boy cartridge 0x4000 selects the
 *     RAM bank and 0x0A at 0 switches its RAM on (inferred, from the Game Boy's usual cartridge controllers).
 *   - The N64 C is void and leaves that result in v0, which func_80005248 and func_80005390 read.
 */
void func_800051A8(void) {
    bzero(&D_80063330, 0x20);
    D_8006334F = 0;
    if (func_80039010(&D_80063270, 1, 0x4000, &D_80063330, 0x20) == 0) {
        bzero(&D_80063330, 0x20);
        D_8006334F = 0xA;
        func_80039010(&D_80063270, 1, 0, &D_80063330, 0x20);
    }
}
