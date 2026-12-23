#include "common.h"

typedef struct Node {
    struct Node *unk0;
    struct Node *unk4;
} Node;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80141E64_ovl5 */
void func_80141E64_ovl5(Node *, Node *);
#endif

#ifdef TARGET_PC
/* PC: the objects are LayerObjects (port_decls.h). */
void func_80141E30_ovl5(LayerObject *parent, LayerObject *child) {
    LayerObject *firstChild = parent->child;

    if (firstChild != child) {
        if (firstChild != NULL) {
            func_80141E64_ovl5(firstChild, child);
        } else {
            parent->child = child;
        }
    }
}
#else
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
#endif
