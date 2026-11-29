#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 state;
    u8 pad8[4];
    u16 cur;
    u8 padE[2];
    u16 target;
    u8 pad12[6];
    s32 timer;
    u8 pad20[8];
    s32 val;
    u8 pad28[0x1A];
    s16 mode;
} S105;
typedef struct { u8 pad[0x9E]; u16 flags; } S105b;
extern S105 *D_8015A6F0;
extern S105b *D_8016B8E8;
extern s32 func_8012DFF4(void *, s32);
extern void func_800FCEB4(s32);

void func_80105BDC(void) {
    S105 *p = D_8015A6F0;
    s32 st = p->state;
    u16 v;
    s32 r;
    switch (st) {
    case 0:
        switch (p->mode) {
        case 0:
        case 2:
            v = 0x200;
            if (D_8016B8E8->flags & 2) v = 0x100;
            break;
        case 1:
        case 3:
            v = 0x400;
            if (D_8016B8E8->flags & 2) v = 0x800;
            break;
        default:
            v = 0;
            break;
        }
        D_8015A6F0->target = v;
        r = func_8012DFF4(p, st);
        D_8015A6F0->state++;
        D_8015A6F0->timer = r % 18 + 25;
        break;
    case 1:
        p->cur = p->target;
        if (--p->timer < 0 || p->val != st) {
            func_800FCEB4(0);
        }
        break;
    }
}
