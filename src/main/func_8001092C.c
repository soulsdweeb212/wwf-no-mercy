#include "common.h"

typedef struct Obj {
    char pad0[6];
    s16 unk6;
    char pad8[6];
    s16 unkE;
} Obj;

void func_8001092C(Obj *obj) {
    obj->unk6 = 0;
    obj->unkE = 0;
}
