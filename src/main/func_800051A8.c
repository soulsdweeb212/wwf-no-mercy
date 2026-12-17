#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80039010; bzero and D_80063270 are declared below */
s32 bzero(s32 *, s32);
s32 func_80039010(s32 *, s32, s32, s32 *, s32);
extern s32 D_80063270;
#endif
#ifdef TARGET_PC
/* PC: bzero with the types of its definition (src/main/bzero.c; port.h renames it port_bzero). D_80063270 is the
 * Transfer Pak's record that func_80039010 (libultra's osGbpakReadWrite) takes as a u8 *, as the other Transfer Pak
 * files declare it. */
void bzero(void *, s32);
extern u8 D_80063270[];
/* PC: D_8006334F is the last of the 0x20 bytes at D_80063330 (0x80063330 + 0x1F), the buffer that is written to the
 * cartridge; on the PC two names would be two variables, so it is reached through the buffer (pc_rules.md 3.8). */
extern u8 D_80063330[0x20];
#define D_8006334F D_80063330[0x1F]
#else
extern s32 D_80063330;
extern s8 D_8006334F;
#endif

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
#ifdef TARGET_PC
/* PC: the N64 version returns nothing and leaves in v0 the result of its last osGbpakReadWrite (func_80039010): the
 * first one's when it fails, else the second one's (asm: no instruction writes v0 after either jal). func_80005248 and
 * func_80005390 read it, so the PC version returns it. */
s32 func_800051A8(void) {
    s32 result;

    bzero(D_80063330, 0x20);
    D_8006334F = 0;
    result = func_80039010(D_80063270, 1, 0x4000, D_80063330, 0x20);
    if (result == 0) {
        bzero(D_80063330, 0x20);
        D_8006334F = 0xA;
        result = func_80039010(D_80063270, 1, 0, D_80063330, 0x20);
    }
    return result;
}
#else
void func_800051A8(void) {
    bzero(&D_80063330, 0x20);
    D_8006334F = 0;
    if (func_80039010(&D_80063270, 1, 0x4000, &D_80063330, 0x20) == 0) {
        bzero(&D_80063330, 0x20);
        D_8006334F = 0xA;
        func_80039010(&D_80063270, 1, 0, &D_80063330, 0x20);
    }
}
#endif
