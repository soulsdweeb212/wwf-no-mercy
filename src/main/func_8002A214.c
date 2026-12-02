#include "common.h"

typedef struct Chan {
    char pad0[0xD2];
    s8 unkD2;
} Chan;

u8 *func_8002A214(Chan *chan, u8 *p) {
    chan->unkD2 = 1;
    return p;
}
