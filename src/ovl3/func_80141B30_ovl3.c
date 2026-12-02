#include "common.h"

typedef struct Obj {
    char pad0[2];
    s8 unk2;
} Obj;

extern s32 D_8015B898;

Obj *func_80141A78_ovl3(s32, s32);

s8 func_80141B30_ovl3(void) {
    return func_80141A78_ovl3(0xD, D_8015B898)->unk2;
}
