#include "common.h"

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    s32 state;
    u32 addr;
    s32 w10;
} Node;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3;
    void *p4;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
} Ent;

s32 func_8002EDA0(s32, void *, s32);
extern Node *D_8008D2E0;
extern Node *D_8008D2E4;
extern Ent *D_8008D2EC;
extern u32 D_8008D2F4;
extern s32 D_8008D2F8;
extern u8 D_8008D300[];
extern s32 D_8008D318;
extern s32 D_8009FDE4;
extern u32 D_800A8954;

Node *func_8002B12C(u32 addr, u32 size) {
    Node *cur, *prev, *n;
    s32 t1;
    Ent *e;
    s32 idx;
    u32 end, len;

    if ((addr & 0xFF000000) == 0xFF000000) {
        t1 = D_8009FDE4;
        addr &= 0xFFFFFF;
        addr += 0x140000;
    } else {
        if (D_800A8954 & 1) {
            return NULL;
        }
        t1 = D_8008D318;
    }
    prev = NULL;
    end = addr + size;
    cur = D_8008D2E0;
    if (cur != NULL) {
        len = D_8008D2F4;
        do {
            u32 ca = cur->addr;
            if (addr < ca) {
                break;
            }
            if (!(ca + len < end)) {
                cur->state = 2;
                return cur;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != NULL);
    }
    n = D_8008D2E4;
    if (n == NULL) {
        return D_8008D2E0;
    }
    D_8008D2E4 = n->next;
    if (prev != NULL) {
        Node *nx = prev->next;
        n->next = nx;
        if (nx != NULL) {
            nx->prev = n;
        }
        n->prev = prev;
        prev->next = n;
    } else {
        n->prev = NULL;
        n->next = D_8008D2E0;
        if (D_8008D2E0 != NULL) {
            D_8008D2E0->prev = n;
        }
        D_8008D2E0 = n;
    }
    idx = D_8008D2F8;
    n->addr = addr & ~1;
    n->state = 2;
    D_8008D2F8 = idx + 1;
    e = &D_8008D2EC[idx];
    e->b2 = 0;
    e->p4 = D_8008D300;
    e->w8 = n->w10;
    e->wc = n->addr;
    e->w10 = D_8008D2F4;
    func_8002EDA0(t1, e, 0);
    return n;
}
