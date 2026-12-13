#include "common.h"

extern f64 D_80055BA0, D_80055BA8, D_80055BB0, D_80055BB8;
#ifdef TARGET_PC /* on PC, the pointer that it is */
extern u8 *D_8006A224;
#else
extern s32 D_8006A224;
#endif

f32 func_80011270(f32 x);

#ifdef TARGET_PC /* on PC, it returns the address as a pointer */
u8 *func_80011D30(s16 i) {
#else
s32 func_80011D30(s16 i) {
#endif
    s32 off = i * 0x24 + 0xFFF98D7C;
    return D_8006A224 + off + 0x14;
}
