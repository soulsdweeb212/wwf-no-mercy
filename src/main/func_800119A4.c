#include "common.h"

extern s32 D_80047FF4;
extern struct P4 { u16 a, b; } *D_8006A220;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000062C, func_800007D4, func_8000093C and func_80003BD0 */
extern s32 func_8000062C(s32, void *, s32);
extern void *func_800007D4(s32);
extern s32 func_8000093C(void *);
extern s32 func_80003BD0(s32 *, s32);
#endif

void func_800119A4(void) {
    s32 sp10[4];
    u32 i;
    struct P4 *p;
    if (D_80047FF4 != 0) {
        D_8006A220 = func_800007D4(0x5A6C);
        p = func_800007D4(4);
        for (i = 0; i < 0x169B; i++) {
            func_80003BD0(sp10, (i + 0x2DD9) & 0xFFFF);
            func_8000062C(sp10[0], p, 4);
            D_8006A220[i].a = p->a;
            D_8006A220[i].b = p->b;
        }
        func_8000093C(p);
        D_80047FF4 = 0;
    }
}
