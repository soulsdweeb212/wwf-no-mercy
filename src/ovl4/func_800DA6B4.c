#include "common.h"

#ifdef TARGET_PC
/* PC: the index is a resource id from 0x4C5 to 0x4EA, so on the N64 the two names stand for addresses 0x98A bytes
 * before their tables in the ROM's data (0x80144670 and 0x801446BC). No variable can stand there on the PC, so there
 * each is the table itself, 38 entries from the one for 0x4C5 on. */
extern u16 D_80143CE6[38], D_80143D32[38];
#define D_80143CE6 ((u16 *)((uptr)D_80143CE6 - 0x98A))
#define D_80143D32 ((u16 *)((uptr)D_80143D32 - 0x98A))
#else
extern u16 D_80143CE6[], D_80143D32[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80152000 */
extern s32 D_80152000, D_8015202C;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB420 */
extern void func_800DB420(s32, s32, s32, f32, f32);
#endif

#ifdef TARGET_PC /* on PC, arg0 is the address of a display-list pointer */
void func_800DA6B4(Gfx **arg0, s16 arg1) {
#else
void func_800DA6B4(s32 arg0, s16 arg1) {
#endif
    s32 y, x;
    y = D_80143D32[arg1];
    do {
        x = D_80143CE6[arg1];
    } while (0);
#ifdef TARGET_PC /* on PC, D_80152000 is the whole table of addresses; D_8015202C is its entry 0xB */
    func_800DB420(arg0, D_80152000[0xB], D_80152000[0], (f32)(x - 0x10), (f32)y);
#else
    func_800DB420(arg0, D_8015202C, D_80152000, (f32)(x - 0x10), (f32)y);
#endif
}
