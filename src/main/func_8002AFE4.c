#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    s32 unk8;
} Node;

extern Node *D_8008D2E0;
extern Node *D_8008D2E4;
extern s32 D_8008D2F8;
extern s32 D_8008D300;

s32 func_80036CD0(void *, s32 *, s32);

/* takes the waiting messages, then moves every node whose count runs out to the free list */
void func_8002AFE4(void) {
    s32 msg;
    Node *node;
    Node *prev;
    Node *first;

    while (D_8008D2F8 != 0) {
        func_80036CD0(&D_8008D300, &msg, 0);
        D_8008D2F8--;
    }
    node = D_8008D2E0;
    while (node != NULL) {
        if (--node->unk8 == 0) {
            prev = node->prev;
            if (prev != NULL) {
                prev->next = node->next;
            }
            if (node->next != NULL) {
                node->next->prev = node->prev;
            } else {
                D_8008D2E0 = node->prev;
            }
            first = D_8008D2E4;
            node->next = NULL;
            D_8008D2E4 = node;
            node->prev = first;
            node = prev;
        } else {
            node = node->prev;
        }
    }
}
