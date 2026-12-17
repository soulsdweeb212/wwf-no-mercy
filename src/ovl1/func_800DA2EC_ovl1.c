#include "common.h"

void func_80011D64(void);
void func_800140B4(s16, s32, s32);
void func_80014E44(s16, s32);
void func_80015D2C(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001B220 */
void func_8001B220(u8);
#endif
void func_8001E7A4(s32);
void func_80023E9C(void);
void func_800E5C30_ovl1(void);
extern u8 D_80097FD8;
extern s16 D_8009EDD4;
extern u8 D_800BD5A0;

void func_800DA2EC_ovl1(void) {
    s32 i;

    func_80011D64();
    D_8009EDD4 = 0;
    func_800E5C30_ovl1();
    func_80023E9C();
    for (i = 0; i < 4; i++) {
        func_800140B4(i, 0, 0);
        func_80014E44(i, 0x80);
    }
    if (D_80097FD8 != 0) {
        func_8001B220(D_800BD5A0);
    }
    func_80015D2C(1);
    func_8001E7A4(0);
}
