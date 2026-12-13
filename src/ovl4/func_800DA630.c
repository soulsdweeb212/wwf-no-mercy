#include "common.h"

extern u16 D_80143CE6[], D_80143D32[];
#ifndef TARGET_PC /* on PC, the entries are read from D_80152000 (see func_800DA630) */
extern s32 D_80150CEC[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB420 */
extern void func_800DB420(s32, s32, s32, f32, f32);
#endif

#ifdef TARGET_PC
/* PC: arg0 is the address of a display-list pointer. The N64 code counts the 4-byte addresses from D_80150CEC, 0x4C5
 * entries below D_80152000, the table that func_800DAAE4 fills with the resources 0x4C5 to 0x4ED. A pointer has 8 bytes
 * on the PC, so the PC counts from the table itself. */
void func_800DA630(Gfx **arg0, s16 arg1, s16 arg2) {
    func_800DB420(arg0, D_80152000[arg1 - 0x4C5], D_80152000[arg2 - 0x4C5], (f32)D_80143CE6[arg1],
                  (f32)D_80143D32[arg1]);
}
#else
void func_800DA630(s32 arg0, s16 arg1, s16 arg2) {
    func_800DB420(arg0, D_80150CEC[arg1], D_80150CEC[arg2], (f32)D_80143CE6[arg1], (f32)D_80143D32[arg1]);
}
#endif
