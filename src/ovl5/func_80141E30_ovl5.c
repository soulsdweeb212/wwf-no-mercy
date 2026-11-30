#include "common.h"

typedef struct Node {
    struct Node *unk0;
    struct Node *unk4;
} Node;

void func_80141E64_ovl5(Node *, Node *);

/* Puts arg1 at the end of arg0's list of children. */
void func_80141E30_ovl5(Node *arg0, Node *arg1) {
    Node *p = arg0->unk0;

    if (p != arg1) {
        if (p != NULL) {
            func_80141E64_ovl5(p, arg1);
        } else {
            arg0->unk0 = arg1;
        }
    }
}
