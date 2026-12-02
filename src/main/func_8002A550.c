#include "common.h"

typedef struct Chan {
    char pad0[0xD4];
    u8 unkD4;
} Chan;

u8 *func_8002A550(Chan *chan, u8 *p) {
    chan->unkD4 = *p;
    return p + 1;
}
