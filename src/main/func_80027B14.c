#include "common.h"

typedef struct Obj {
    char pad0[0x10];
    s32 unk10;
} Obj;

extern Obj *D_8008D2A8;

void *func_80027B14(Obj *obj) {
    if (obj != NULL && obj->unk10 < 0) {
        D_8008D2A8 = obj;
    }
    return D_8008D2A8;
}
