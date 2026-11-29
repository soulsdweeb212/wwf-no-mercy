#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} S80003BD0;

void func_80003BD0(S80003BD0 *, s32);
void func_80003C94(S80003BD0 *, s32, void *);
extern s16 D_80103860;
extern u8 D_80103870[];

void func_800D9CC0_ovl1(s16 arg0) {
    S80003BD0 sp10;
    S80003BD0 sp20;
    u16 id;

    if (arg0 != D_80103860) {
        id = arg0;
        func_80003BD0(&sp10, id);
        if (sp10.c < 0x401) {
            func_80003C94(&sp20, id, D_80103870);
            D_80103860 = arg0;
        }
    }
}
