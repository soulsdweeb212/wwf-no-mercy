#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530; nothing else here is used on PC */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern void func_8001AC44(s32, void *);
extern s32 D_80047E90;
extern u8 D_80097FE0[];
extern u8 D_80097FE2[];
extern u8 func_800F4BAC[];

s8 func_8000AB9C(void);
#endif

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters and reads overlay 1's data at an address that is code in the PC program.
 * - Its caller's a0 and a1 reach func_8000B530 unchanged, as its two arguments (no instruction before the jal writes
 *   them). The PC takes them and passes them on. func_8000B530 returns nothing on the N64 and leaves the record's
 *   address in v0; its PC version returns it.
 * - The N64 reads the s32 at func_800F4BAC + 0x528 + k * 12 (0x800F50D4 + k * 12), k being the byte at
 *   offset 0x4B from the address that func_8000B530 leaves in v0; the s32 lies in a table of overlay 1's data. In
 *   the PC program the table's address holds compiled code of overlay 4, and the values
 *   follow no rule that the PC could compute, so the PC reads them from the ROM: overlay 1's data starts at ROM
 *   0x702F0 (address 0x800F2940), so entry k's s32 lies at ROM 0x72A84 + k * 12. The table has 58 entries; for a
 *   larger k the N64 would read other data of overlay 1, and the PC stops with a message. */
#define ROM_OVL1_TABLE_S32 0x72A84u
s32 func_8000AB64(s32 a, s32 b) {
    u8 word[4];
    u8 k;

    k = func_8000B530(a, b)[0x4B];
    if (k >= 58) {
        port_fatal("func_8000AB64: index %d is past the 58 entries of overlay 1's table", k);
    }
    port_rom_read(word, ROM_OVL1_TABLE_S32 + k * 12u, sizeof(word));
    return (s32)READ_BE32(word);
}
#else
s32 func_8000AB64(void) {
    return *(s32 *)(func_800F4BAC + 0x528 + func_8000B530()[0x4B] * 12);
}
#endif


