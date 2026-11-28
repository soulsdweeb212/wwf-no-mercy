#include "common.h"

/* identical to initObjectNodeLists in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Allocate and wire up an object's node lists from its config record: the head/tail
 * list nodes, a per-slot record array (each record owns a chained sub-object), and
 * the free-node list. Records are linked into the object, sub-objects chained together,
 * and the pool handle is stored back on the object. */
void *func_80033B90(s32, s32, s32, s32, s32);
void func_800310D8(void *);
void func_80031020(void *, void *, s32);
void func_8003107C(void *, void *, s32);
void func_80034270(void *, s32, void *, s32);
void func_80032B50(void *, s32, void *);
void func_80033AFC(void *, void *);
void func_80030EE4(void *, s32, s32);
void func_80031900(void *, s32, s32);
void func_80030F94(void *, s32);
void func_80032D6C(void *, s32, void *);
void func_80030E2C(void *, s32);
void func_80032240(void *, s32, void *);
void func_80031D0C(void *, s32, void *);
void func_80033A78(void *, s32, void *);

typedef struct {
    void *next;
    void *prev;
    s32 f8;
    void *subC;
    u8 subA[0x48];
    u8 subB[0x34];
    u8 subCbuf[0x50];
} Nw2Rec20340;
typedef struct {
    void *next;
    u8 pad[0x18];
} Nw2Free20340;

#define W(p, n) (*(s32 *)((p) + (n)))
#define P(p, n) (*(void **)((p) + (n)))

void func_80033C20(u8 *object, u8 *config) {
    Nw2Rec20340 *p;
    Nw2Free20340 *f;
    void *qA, *qC, *r, *tmp, *node, *tmp2;
    s32 pool, i, count, value;

    pool = W(config, 20);
    W(object, 0) = 0;
    count = W(config, 4);
    W(object, 32) = 0;
    W(object, 28) = 0;
    W(object, 60) = count;
    value = W(config, 24);
    W(object, 72) = 160;
    W(object, 68) = value;
    W(object, 36) = W(config, 16);
    node = func_80033B90(0, 0, pool, 1, 28);
    func_800310D8(node);
    P(object, 56) = node;
    P(object, 52) = func_80033B90(0, 0, pool, 1, 76);
    W(object, 64) = 1;
    func_80031020(P(object, 52), func_80033B90(0, 0, pool, W(config, 4), 4), W(config, 4));
    P(object, 48) = func_80033B90(0, 0, pool, 1, 32);
    func_8003107C(P(object, 48), func_80033B90(0, 0, pool, W(config, 4), 4), W(config, 4));
    if (config[28]) func_80034270(object, 0, config, pool);
    else func_80032B50(P(object, 48), 2, P(object, 52));
    W(object, 4) = 0;
    W(object, 8) = 0;
    W(object, 20) = 0;
    W(object, 24) = 0;
    W(object, 12) = 0;
    W(object, 16) = 0;
    tmp = func_80033B90(0, 0, pool, W(config, 4), 220);
    for (i = 0; i < W(config, 4); i++) {
        p = (Nw2Rec20340 *)tmp + i;
        func_80033AFC(p, object + 4);
        p->f8 = 0;
        qA = &p->subA;
        func_80030EE4(qA, W(object, 36), pool);
        func_80031900(qA, 1, 0);
        r = &p->subB;
        func_80030F94(r, pool);
        func_80032D6C(r, 1, qA);
        qC = &p->subCbuf;
        func_80030E2C(qC, pool);
        func_80032240(qC, 1, r);
        func_80031D0C(P(object, 52), 2, qC);
        p->subC = qC;
    }
    func_80033A78(node, 1, P(object, 48));
    tmp2 = func_80033B90(0, 0, pool, W(config, 8), 28);
    P(object, 44) = 0;
    for (i = 0; i < W(config, 8); i++) {
        f = (Nw2Free20340 *)tmp2 + i;
        f->next = P(object, 44);
        P(object, 44) = f;
    }
    W(object, 40) = pool;
}
