#include "common.h"

/* identical to func_80001888 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_800017D0(void *);

/* Walks the node's +0x14 child list and recomputes each child's vertex
 * centroid. */
void func_800018A4(void *arg0) {
    void *var_s0;

    var_s0 = *(void **)((u8 *)arg0 + 0x14);
    if (var_s0 != NULL) {
        do {
            func_800017D0(var_s0);
            var_s0 = *(void **)((u8 *)var_s0 + 8);
        } while (var_s0 != NULL);
    }
}
