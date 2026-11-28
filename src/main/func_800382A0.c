#include "common.h"

typedef struct { u32 pad; u32 w4; } Inner;
typedef struct { u16 h0; u16 h2; u32 w4; Inner *p8; u32 flags; } Obj;
extern Obj *D_80054BF4;
s32 __osDisableInt(void);
void __osRestoreInt(s32);

void func_800382A0(u32 arg0) {
    s32 s = __osDisableInt();

    if (arg0 & 1) D_80054BF4->flags |= 8;
    if (arg0 & 2) D_80054BF4->flags &= ~8;
    if (arg0 & 4) D_80054BF4->flags |= 4;
    if (arg0 & 8) D_80054BF4->flags &= ~4;
    if (arg0 & 0x10) D_80054BF4->flags |= 0x10;
    if (arg0 & 0x20) D_80054BF4->flags &= ~0x10;
    if (arg0 & 0x40) D_80054BF4->flags = (D_80054BF4->flags | 0x10000) & ~0x300;
    if (arg0 & 0x80) {
        D_80054BF4->flags &= 0xFFFEFFFF;
        D_80054BF4->flags |= D_80054BF4->p8->w4 & 0x300;
    }
    D_80054BF4->h0 |= 8;
    __osRestoreInt(s);
}
