#include "common.h"

typedef struct S15D54 {
    s32 f0; s32 pad[4];
    struct S15D54 *f14;
    u8 f18;
} S15D54;
typedef struct T15D54 {
    u8 pad[0x2C];
    s16 f2C; s16 f2E; s32 f30; s32 f34;
} T15D54;
void func_80015D54(void *a) {
    struct { s32 f0; s32 p[4]; T15D54 *f14; u8 f18; } *p = a;
    p->f18 = 0x80;
    p->f0 = 0;
    if (p->f14 != NULL) {
        p->f14->f30 = 0;
        p->f14->f2C = 0;
        p->f14->f2E = 0;
        p->f14->f34 = 0;
    }
}

extern s8 D_80076278[];
extern s16 D_80070D12[];
extern s16 D_80076270[];
extern u8 D_80091DB4[];
extern s32 func_80014E44();
s16 func_800159FC(s16 a, s16 b);

s32 func_80015AAC(s16 a, s16 b, s32 c) {
    if (D_80076278[a] < 0) {
        s16 v = c & 3;
        if (v != D_80070D12[a] || b != D_80076270[a]) {
            D_80070D12[a] = v;
            D_80076270[a] = b;
            D_80076278[a] = 0;
            func_800159FC(a, 0);
        }
    }
    return (u32)~D_80076278[a] >> 31;
}

s16 func_800159FC(s16 a, s16 b) {
    if (b == 1) {
        if (D_80076278[a] >= 0) {
            return 0;
        }
        func_80014E44(a, D_80091DB4[a * 0x1810] & 0x7F);
    } else {
        func_80014E44(a, D_80091DB4[a * 0x1810] | 0x80);
    }
    return b;
}

extern u8 D_800A8BD4[];
extern f32 D_80076CC0[];
extern f32 D_80076CD0[];
extern s16 D_80076CE0[];
extern s16 D_80076CE8[];

void func_80013FFC(s16 a, f32 b, s16 c) {
    if (D_800A8BD4[a * 0x270] & 2) {
        D_800A8BD4[a * 0x270] |= 4;
        D_80076CD0[a] = b;
        D_80076CE0[a] = c;
        D_80076CE8[a] = c;
        if (D_80076CD0[a] > 0.0f) {
            D_80076CC0[a] = 0.0f;
        } else {
            D_80076CC0[a] = 1.0f;
        }
    }
}
