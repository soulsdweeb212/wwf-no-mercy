#include "common.h"

typedef struct { s32 a; s32 b; s32 c; u8 pad[0x4A]; s16 d; u8 pad2[0x28]; u8 flags; } T6F0;
typedef struct { u8 pad[0x14]; s32 v; } T618;
typedef struct { s16 key; s16 val; u8 y; u8 z; } Ent;
extern T6F0 *D_8015A6F0;
extern T618 *D_80159618;
extern s32 func_8012DFF4();
extern void func_800FCEB4(s32);

void func_800FCEB4(s32 arg0) {
    T6F0 *p = D_8015A6F0;
    p->a = arg0;
    p->b = 0;
    p->c = 0;
    p->flags &= 0xFC;
    p->d = D_80159618->v;
    D_8015A6F0->flags |= 1;
}

void func_800FCEFC(s32 arg0) {
    T6F0 *p = D_8015A6F0;
    p->a = arg0;
    p->b = 0;
    p->c = 0;
    p->flags &= 0xFC;
    p->d = D_80159618->v;
    D_8015A6F0->flags |= 2;
}

void func_800FCFA4(Ent *e) {
    s32 n = func_8012DFF4();
    while (e->key != -1 && e->key < n) e++;
    func_800FCEB4(e->val);
    D_8015A6F0->flags &= 0xFC;
    D_8015A6F0->flags |= e->z;
}

void func_800FD040(Ent *e) {
    s32 n;
    if (D_8015A6F0->a == 0) {
        n = func_8012DFF4();
        while (e->key != -1 && e->key < n) e++;
        func_800FCEB4(e->val);
        D_8015A6F0->flags &= 0xFC;
        D_8015A6F0->flags |= e->z;
    }
}
