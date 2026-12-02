#include "common.h"

typedef struct Obj {
    char pad0[0x84];
    u16 unk84;
    char pad86[0x71];
    u8 unkF7;
} Obj;

s32 func_800F01B4(Obj *obj) {
    if (!(obj->unkF7 & 8)) {
        return 0x323D;
    }
    return (-(obj->unk84 & 1) & 0x324C) | 0x3248;
}
