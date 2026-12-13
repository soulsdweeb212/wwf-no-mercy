#include "common.h"

extern u8 D_80052D18[];
extern u16 D_8009FDEA;
extern s32 D_80084E54;
extern u8 D_80085510[];
extern u8 D_80088FF8[];
extern s32 D_8008902C;
extern u8 D_80088F11[][2];
struct W { u8 pad[0x14]; u32 *p; u8 pad2[0xC4]; };
extern struct W D_80088748[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800105B4 */
void func_800105B4(void *, s32, s32);
#endif

s32 func_80025C48(s32 a);

void func_80025B4C(void) {
    s32 *p = &D_80084E54;
    func_800105B4(D_80085510, *p, 4);
    *p = 0;
    func_800105B4(D_80088FF8, D_8008902C, 1);
    D_8008902C = 0;
}

