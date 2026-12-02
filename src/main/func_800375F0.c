#include "common.h"

typedef struct Obj {
    char pad0[4];
    s32 unk4;
} Obj;

extern Obj *D_800537D0;

s32 func_800375F0(Obj *obj) {
    Obj *cur;

    cur = obj;
    if (cur == NULL) {
        cur = D_800537D0;
    }
    return cur->unk4;
}
