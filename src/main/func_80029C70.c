#include "common.h"

struct Q { s32 flags; u8 pad[0x40]; s32 key; u8 pad2[0xF4]; };
extern s32 D_8008D284;
extern struct Q *D_8008D28C;
void func_80029C70(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    struct Q *p = D_8008D28C;
    for (i = 0; i < D_8008D284; i++, p++) {
        if (p->key == arg0) {
            p->flags = (p->flags & arg1) | arg2;
        }
    }
}
