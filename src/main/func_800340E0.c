#include "common.h"

typedef struct { s32 pad0; s32 (*f4)(void *, s32); } Vt;
typedef struct { Vt *vt; char pad[0x10]; s32 f14; } Obj2;
typedef struct { char pad[4]; char f4[0x10]; void *f14; } Node;
void func_80033B1C(void *);
void func_80033AFC(void *, void *);

void func_800340E0(Node *n) {
    void *c;
    while ((c = n->f14) != NULL) {
        func_80033B1C(c);
        func_80033AFC(c, n->f4);
    }
}

typedef struct { s32 w0; s32 w1; } Gfx;


typedef struct { s16 h[20]; s32 pad28; s32 f2C; } Sp;

