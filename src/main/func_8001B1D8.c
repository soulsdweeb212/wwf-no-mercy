#include "common.h"

extern u8 D_8007B098[];
extern u8 D_8007AC40[];
extern s32 D_800500B8[];
extern s32 D_800500BC[];
extern s32 D_800500C0[];
extern u8 D_8007D78C;
extern u8 D_80050890[];
extern f64 D_80055D10;
extern f64 D_80055D18;
extern f32 D_8007D780;
extern f32 D_8007D784;
extern f32 D_8007D788;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 */
void func_80038AC0(void *, s32, s32, s32);
#endif

void func_8001B190(s32 n);

void func_8001B1D8(s32 n) {
    u32 i = 0;
    u8 *p = D_8007B098 + n * 0x294;
    do {
        i += 1;
        *p |= 0x80;
        p += 0xDC;
    } while (i < 3U);
}


