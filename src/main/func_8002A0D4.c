#include "common.h"

typedef struct Chan {
    char pad0[0xBA];
    s8 unkBA;
} Chan;

u8 *func_8002A0D4(Chan *chan, u8 *p) {
    chan->unkBA = 1;
    return p;
}
