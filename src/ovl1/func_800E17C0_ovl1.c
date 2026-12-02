#include "common.h"

typedef struct Point {
    s16 unk0;
    s16 unk2;
} Point;

/* number of entries before the one that ends the list */
s32 func_800E17C0_ovl1(Point *list) {
    s32 n;
    Point *p;

    p = list;
    n = 0;
    while (p->unk2 != 0x7FFF) {
        p++;
        n++;
    }
    return n;
}
