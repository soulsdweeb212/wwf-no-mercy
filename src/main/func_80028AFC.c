#include "common.h"

typedef struct Q {
    u8 pad0[0x3C];
    s32 a3C;
    s32 a40;
    u8 pad1[0x54 - 0x44];
    s32 a54;
    u8 pad2[0x9A - 0x58];
    u16 a9A;
    u8 pad3[0xB2 - 0x9C];
    u16 aB2;
    u16 aB4;
    u8 pad4[0xBF - 0xB6];
    u8 aBF;
    u8 aC0;
    u8 pad5[2];
    u8 aC3;
    u8 aC4;
    u8 aC5;
} Q;

void func_80028AFC(Q *q) {
    if (q->a9A != 0x7FFF) {
        if (q->aB2 != 0) {
            q->a54 = q->a40 + (q->aB2 << 8);
        } else {
            q->a54 = q->a3C - (q->aB4 << 8);
        }
    } else {
        q->a54 = q->a40 + 0x7FFFFFFF;
    }
    q->aC3 = 1;
    q->aC4 = q->aC0;
    q->aC5 = q->aBF;
}

extern s32 D_8008D500;
extern s32 D_8008D504;
extern s32 D_8008D508;
extern s32 D_8008D50C;

s32 func_8002B880(s32 a0, s32 a1, u32 a2, s32 a3) {
    s32 v1;
    s32 v0;
    v1 = ((((u32)(a0 * a1 + a2 - 1) / a2) / 184) + 1) * 184;
    D_8008D500 = v1;
    D_8008D504 = v1 - 184;
    D_8008D508 = v1 + 184;
    v0 = (u32)(v1 * a3) / 100;
    D_8008D50C = v0;
    return v1 + (v0 + 184);
}

void func_8002CD88(s32);

typedef struct R {
    u8 pad0[0x48];
    s32 a48;
    s32 a4C;
    s32 a50;
    u8 pad1[2];
    s16 a5A;
    u8 pad2[0x74 - 0x5C];
    s32 a74;
    s32 a78;
    s32 *a7C;
    s32 *a80;
    s32 a84;
} R;

s32 func_8002C4E8(R *r, s32 op, s32 *arg) {
    switch (op) {
    case 9:
        r->a84 = 1;
        break;
    case 3:
        if (r->a80 == NULL) {
            r->a7C = arg;
        } else {
            *r->a80 = (s32)arg;
        }
        r->a80 = arg;
        break;
    case 4:
        r->a78 = 1;
        r->a84 = 0;
        r->a5A = 1;
        r->a74 = 0;
        r->a4C = 0;
        r->a50 = 1;
        r->a48 = 0;
    default:
        func_8002CD88(op);
        break;
    }
    return 0;
}

typedef struct N {
    struct N *next;
    s32 pad;
    struct { u8 p[0x16]; s16 v; } *info;
    u8 pad2[0x88 - 0xC];
    s32 busy;
} N;
typedef struct M {
    u8 pad[4];
    void *a4;
    u8 pad2[8];
    N *aC;
    void *a10;
    void *a14;
} M;
extern M *D_80053414;
void func_80033AFC(void *, void *);
void func_80033B1C(void *, void *);

s32 func_8002DE18(void **out, s16 key) {
    s32 found = 0;
    void *s = D_80053414->a14;
    N *n;
    if (s != NULL || (s = D_80053414->a4) != NULL) {
        *out = s;
        func_80033B1C(s, out);
        func_80033AFC(s, (u8 *)D_80053414 + 0xC);
        return 0;
    }
    n = D_80053414->aC;
    if (n != NULL) {
        do {
            if (key >= n->info->v && n->busy == 0) {
                *out = n;
                found = 1;
                key = n->info->v;
            }
            n = n->next;
        } while (n != NULL);
    }
    return found;
}
