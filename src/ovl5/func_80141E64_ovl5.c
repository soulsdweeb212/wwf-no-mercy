#include "common.h"

typedef struct Node {
    struct Node *unk0;
    struct Node *unk4;
} Node;

#ifdef TARGET_PC
/* PC: the objects are LayerObjects (port_decls.h). */
void func_80141E64_ovl5(LayerObject *sibling, LayerObject *object) {
    LayerObject *next = sibling->next;

    if (next != object) {
        if (next != NULL) {
            func_80141E64_ovl5(next, object);
        } else {
            sibling->next = object;
        }
    }
}
#else
/* Puts arg1 at the end of the list that arg0 is in. */
void func_80141E64_ovl5(Node *arg0, Node *arg1) {
    Node *p = arg0->unk4;

    if (p != arg1) {
        if (p != NULL) {
            func_80141E64_ovl5(p, arg1);
        } else {
            arg0->unk4 = arg1;
        }
    }
}
#endif
