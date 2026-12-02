#include "common.h"

typedef struct Node {
    struct Node *next;
    void *unk4;
    char pad8[2];
    u16 unkA;                           /* number of users */
} Node;

extern Node *D_80047EB4;

void func_8000093C(void *);

/* gives back one use of the block; frees it after the last one */
void func_8000BDF0(void *data) {
    Node *node;
    Node *prev;

    node = D_80047EB4;
    prev = NULL;
    while (node != NULL) {
        if (node->unk4 == data) {
            break;
        }
        prev = node;
        node = node->next;
    }
    if (node != NULL) {
        node->unkA--;
        if (node->unkA == 0) {
            if (prev == NULL) {
                D_80047EB4 = node->next;
            } else {
                prev->next = node->next;
            }
            func_8000093C(node->unk4);
            node->unk4 = NULL;
            func_8000093C(node);
        }
    }
}
