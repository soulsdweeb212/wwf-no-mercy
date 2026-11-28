#include "common.h"

/* identical to func_8002023C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Unlink node arg0 from its doubly-linked list (next at +0, prev at +4). */
void func_80033B1C(void *arg0) {
    void *next;
    void **prev;

    next = *(void **)((s8 *)arg0 + 0);
    if (next != NULL) {
        *(void **)((s8 *)next + 4) = *(void **)((s8 *)arg0 + 4);
    }
    prev = *(void ***)((s8 *)arg0 + 4);
    if (prev != NULL) {
        *prev = *(void **)((s8 *)arg0 + 0);
    }
}
