#include "common.h"

typedef struct Node {
    struct Node *unk0;
    struct Node *unk4;
} Node;

s32 func_80141034_ovl5(Node *, s32, s32, s32);

/* Runs func_80141034_ovl5 on the children and the next ones of arg0, then on arg0. */
s32 func_80140FB4_ovl5(Node *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 r = 0;

    if (arg0 != NULL) {
        func_80140FB4_ovl5(arg0->unk0, arg1, arg2, arg3);
        func_80140FB4_ovl5(arg0->unk4, arg1, arg2, arg3);
        r = func_80141034_ovl5(arg0, arg1, arg2, arg3);
    }
    return r;
}
