#include "common.h"

typedef struct Chan {
    char pad0[0xAC];
    s16 unkAC;
} Chan;

u8 *func_8002A614(Chan *chan, u8 *p) {
    chan->unkAC = 0;
    return p;
}
