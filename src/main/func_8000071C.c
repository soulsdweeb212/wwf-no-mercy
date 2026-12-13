#include "common.h"

extern s32 D_800435F4[];
extern s32 D_80057184;
void func_8000071C(s32 arg0) {
    D_80057184 = D_800435F4[arg0 & 1];
}

struct A { s32 a, b, c, d, e, f; s8 g, h, i; };
void func_80038820(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 */
void func_80038AC0(void *, s32, s32, s32);
#endif

struct B { s32 a, b, c; s32 pad[0x1B-3+0]; };
struct E { s32 a, b, c, pad0[0x24/4-3], d, e; s16 f, g; s32 h, i; s32 pad[(0xB8-0x38)/4]; };
extern struct E *D_80060B90;
extern s16 D_800619B0;

