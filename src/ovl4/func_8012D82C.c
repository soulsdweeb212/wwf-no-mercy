#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct Node {
    char pad0[0x2C];
    SLOT_OF(struct Node) next;
} Node;
typedef struct { Node *first; Node *last; } Seg;
typedef struct {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[6];
    u16 unk8A;
    char pad8C[0x70];
    Vec3f pos;
    char pad108[0x18];
    Vec3f base;
} E;
extern Seg *D_80146BF0[];
extern Seg *D_80147E20[];
extern Seg *D_8014B704[];
extern Seg *D_8014BC8C[];
extern Seg *D_8014C500[];
extern Seg **D_8014D390[];
extern Seg **D_8014D3A0[];
extern Seg **D_8014DA2C[];
extern f64 D_80151090;
extern f64 D_80151098;
extern s32 D_80159628;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 and func_8012F050 */
void func_8012EE14(Vec3f *, void *, Vec3f *);
s32 func_8012F050(Vec3f *, Vec3f *, Node *, s32, f32 *, s32);
#endif

s32 func_8012D82C(E *e, void *arg1, f32 *arg2, Node **arg3) {
    Vec3f p;
    Vec3f q;
    f32 d;
    Seg **list;
    Seg *seg;
    Node *n;
    Node *hit;
    f32 best;

    if (e->unk82 & 2) {
        p = e->pos;
        p.y += D_80151090;
        if (e->unk8A & 0x800) {
            switch (e->unk60) {
            case 0:
            case 2:
                p.x = e->base.x;
                break;
            case 1:
            case 3:
                p.z = e->base.z;
                break;
            }
        }
    } else {
        p = e->base;
        p.y = e->pos.y + D_80151098;
    }
    func_8012EE14(&p, arg1, &q);
    if (e->unk82 & 1) {
        list = D_80146BF0;
    } else if (e->unk82 & 2) {
        list = D_8014D390[e->unk60];
    } else if (e->unk82 & 4) {
        s32 i;
        if (D_80159628 < 10) {
            i = 0;
        } else {
            i = D_80159628 - 9;
        }
        list = D_8014DA2C[i];
    } else if (e->unk82 & 0x40) {
        list = D_80147E20;
    } else if (e->unk82 & 0x80) {
        list = D_8014BC8C;
    } else if (e->unk82 & 0x100) {
        list = D_8014B704;
    } else if (e->unk82 & 0x400) {
        list = D_8014D3A0[e->unk60];
    } else {
        list = D_8014C500;
    }
    seg = *list;
    best = 10000.0f;
    hit = NULL;
    while (seg != NULL) {
        n = seg->first;
        while (1) {
            if (func_8012F050(&p, &q, n, 0, &d, 0) != 0 && d < best) {
                best = d;
                hit = n;
            }
            if (n == seg->last) {
                break;
            }
            n = SLOT_PTR(struct Node, n->next);
        }
        list++;
        seg = *list;
    }
    if (hit != NULL) {
        if (arg2 != NULL) {
            *arg2 = best;
        }
        if (arg3 != NULL) {
            *arg3 = hit;
        }
        return 1;
    }
    return 0;
}
