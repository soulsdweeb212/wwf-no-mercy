#include "common.h"

typedef struct R {
    u8 pad0[0x48];
    s32 a48;
    s32 a4C;
    s32 a50;
    u8 pad1[6];
    s16 a5A;
    u8 pad2[0x74 - 0x5C];
    s32 a74;
    s32 a78;
    s32 *a7C;
    s32 *a80;
    s32 a84;
} R;

void func_8002CD88(R *, s32);

s32 func_8002C4E8(R *r, s32 op, s32 *arg) {
    switch (op) {
    case 3:
        if (r->a80 != NULL) {
            *r->a80 = (s32)arg;
        } else {
            r->a7C = arg;
        }
        r->a80 = arg;
        break;
    case 4:
        op = 4;
        r->a78 = 1;
        r->a84 = 0;
        r->a5A = 1;
        r->a74 = 0;
        r->a4C = 0;
        r->a50 = 1;
        r->a48 = 0;
        func_8002CD88(r, op);
        break;
    case 9:
        r->a84 = 1;
        break;
    default:
        func_8002CD88(r, op);
        break;
    }
    return 0;
}
