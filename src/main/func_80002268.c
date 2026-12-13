#include "common.h"

typedef struct Node {
    struct Node *unk0;                  /* the parent */
    struct Node *unk4;                  /* the first child */
    struct Node *unk8;                  /* the next sibling */
    char padC[0x10];
    f32 unk1C[4][4];                    /* against the parent */
    f32 unk5C[4][4];                    /* in the world */
} Node;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(void *, void *, void *);
#endif
void bcopy(void *, void *, s32);

/* world matrices of a node, its siblings and all their children */
void func_80002268(Node *first) {
    Node *node;

    node = first;
    while (node != NULL) {
        if (node->unk0 == NULL) {
            bcopy(node->unk1C, node->unk5C, 0x40);
        } else {
            func_80001E08(node->unk1C, node->unk0->unk5C, node->unk5C);
        }
        if (node->unk4 != NULL) {
            func_80002268(node->unk4);
        }
        node = node->unk8;
    }
}
