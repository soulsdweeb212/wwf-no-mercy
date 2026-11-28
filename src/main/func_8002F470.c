#include "common.h"

extern s32 func_8002F590(void *, u8 *);
extern s32 func_8002F630(u8 *, u8 *, int, s32 *);
extern s32 func_8002F820(u8 *, u8 *, u8);
extern s32 func_8002FC40(u8 *, u8 *, u8 *);
extern s32 func_8002FE00(u8 *, u8 *);
extern u8 D_80053470[];

typedef struct { u8 *a; u8 *b; s32 c; } S470;

s32 func_8002F470(u8 *arg0, S470 *arg1, u8 *arg2) {
    s32 sp10[2];
    u8 sp18;
    s32 r;
    s32 i;
    u8 *p;

    sp18 = 0;
    arg1->b = arg2;
    arg1->a = arg0;
    arg1->c = 0;
    r = func_8002FC40(arg0, arg2, &sp18);
    if (r != 0) return r;
    if (func_8002FE00(arg0, arg2) != 0) return 4;
    for (i = 0; i < 5; i++) {
        r = func_8002F820(arg0, arg2, D_80053470[i]);
        if (r != 0) return r;
    }
    p = &sp18;
    r = func_8002FC40(arg0, arg2, p);
    if (r != 0) return r;
    if (sp18 & 2) return 0xF;
    sp10[0] = 0x100;
    r = func_8002F630(arg0, arg2, 0, sp10);
    if (r != 0) return r;
    r = func_8002F590(arg1, p);
    if (r & 0xFF00) r = 5;
    return r;
}
