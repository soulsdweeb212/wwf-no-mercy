#include "common.h"

typedef struct Chan {
    char pad0[0xBC];
    u8 unkBC;
} Chan;

u8 *func_8002A434(Chan *chan, u8 *p) {
    chan->unkBC = *p;
    return p + 1;
}
