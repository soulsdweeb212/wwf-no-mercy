#include "common.h"

u8 func_80130C6C_ovl5(s16 file, s32 i, s32 *arg2, u8 *arg3, u8 *name, u8 *text, u8 *arg6, s16 *arg7, s16 *arg8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
extern s16 D_801507B0;
extern u8 D_80147A30;

void func_80130108_ovl5(s32 i) {
    u8 name[0x40];
    u8 text[0x40];
    s32 price = 0;
    u8 kind = 0;
    u8 unk;
    s16 a;
    s16 b;
    s32 id;

    func_80130C6C_ovl5(D_801507B0, i, &price, &kind, name, text, &unk, &a, &b);
    func_801409D4_ovl5(1, D_80147A30 == 0 ? 11 : 10, 0, 0x80, 0, 0);
    D_80147A30 ^= 1;
    id = D_80147A30 == 0 ? 11 : 10;
    func_8013AB54_ovl5(1, id, 0x69, 0xB2, 0x10, 0x10, text, 5, -1, -1);
    func_801409D4_ovl5(1, id, 8, 0xFF96FF96, 0, 0);
    func_801409D4_ovl5(1, id, 0, 0x8005, 0, 0);
}
