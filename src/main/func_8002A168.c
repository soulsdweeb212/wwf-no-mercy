#include "common.h"

typedef struct Chan {
    char pad0[0xD7];
    s8 unkD7;
} Chan;

u8 *func_8002A168(Chan *chan, u8 *p) {
    chan->unkD7 = 0;
    return p;
}
