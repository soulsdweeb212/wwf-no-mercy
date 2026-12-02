#include "common.h"

typedef struct Obj {
    char pad0[2];
    u16 unk2;
} Obj;

Obj *func_8000A7D8();

u16 func_8000AEE8(void) {
    return func_8000A7D8()->unk2;
}
