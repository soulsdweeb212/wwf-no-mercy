#include "common.h"

typedef struct Obj {
    char pad0[0xA6];
    s16 unkA6;
} Obj;

void func_8012F83C(Obj *obj) {
    obj->unkA6 = -1;
}
