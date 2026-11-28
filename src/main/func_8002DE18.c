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
        if (r->a80 == NULL) {
            r->a7C = arg;
        } else {
            *r->a80 = (s32)arg;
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

typedef struct N {
    struct N *next;
    s32 pad;
    struct { u8 p[0x16]; s16 v; } *info;
    u8 pad2[0x88 - 0xC];
    s32 busy;
} N;
typedef struct M {
    u8 pad[4];
    N *a4;
    u8 pad1[4];
    N *aC;
    u8 pad2[4];
    N *a14;
} M;
extern M *D_80053414;
void func_80033AFC(void *, void *);
void func_80033B1C(void *);

s32 func_8002DE18(N **out, s16 key) {
    s32 found = 0;
    N *s = D_80053414->a14;
    if (s != NULL || (s = D_80053414->a4) != NULL) {
        *out = s;
        func_80033B1C(s);
        func_80033AFC(s, (u8 *)D_80053414 + 0xC);
    } else {
        s = D_80053414->aC;
        if (s != NULL) {
            do {
                if (key >= s->info->v && s->busy == 0) {
                    *out = s;
                    found = 1;
                    key = s->info->v;
                }
                s = s->next;
            } while (s != NULL);
        }
    }
    return found;
}
