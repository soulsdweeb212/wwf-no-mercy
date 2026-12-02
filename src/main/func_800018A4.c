#include "common.h"

/* identical to func_80001888 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_800017D0(void *);

/* Walks the node's +0x14 child list and recomputes each child's vertex
 * centroid. */
void func_800018A4(void *arg0) {
    void *child;

    child = *(void **)((u8 *)arg0 + 0x14);
    if (child != NULL) {
        do {
            func_800017D0(child);
            child = *(void **)((u8 *)child + 8);
        } while (child != NULL);
    }
}
