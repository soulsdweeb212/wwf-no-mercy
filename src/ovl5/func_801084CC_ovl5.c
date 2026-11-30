#include "common.h"

typedef struct { s32 a, b, c, d; } S80003BD0;

typedef struct {
    s16 id;
    s32 unk4;
    u8 data[0x10];
} Unk8014EDD0;

void func_80003BD0(S80003BD0 *, s32);
void func_80003C94(S80003BD0 *, s32, void *);
extern Unk8014EDD0 D_8014EDD0;

Unk8014EDD0 *func_801084CC_ovl5(s16 arg0) {
    S80003BD0 a;
    S80003BD0 b;

    if (D_8014EDD0.id != arg0) {
        func_80003BD0(&a, (u16)arg0);
        func_80003C94(&b, (u16)arg0, D_8014EDD0.data);
        D_8014EDD0.id = arg0;
        D_8014EDD0.unk4 = a.c;
    }
    return &D_8014EDD0;
}
