#include "common.h"

typedef struct Node {
    struct Node *unk0;
    struct Node *unk4;
} Node;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80141034_ovl5 */
s32 func_80141034_ovl5(Node *, s32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: the object is a LayerObject (port_decls.h), and the values are as wide as a pointer. */
s32 func_80140FB4_ovl5(LayerObject *object, s32 op, intptr_t value1, intptr_t value2) {
    s32 result = 0;

    if (object != NULL) {
        func_80140FB4_ovl5(object->child, op, value1, value2);
        func_80140FB4_ovl5(object->next, op, value1, value2);
        result = func_80141034_ovl5(object, op, value1, value2);
    }
    return result;
}
#else
/* Runs func_80141034_ovl5 on the children and the next ones of arg0, then on arg0. */
s32 func_80140FB4_ovl5(Node *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 r = 0;

    if (arg0 != NULL) {
        func_80140FB4_ovl5(arg0->unk0, arg1, arg2, arg3);
        func_80140FB4_ovl5(arg0->unk4, arg1, arg2, arg3);
        r = func_80141034_ovl5(arg0, arg1, arg2, arg3);
    }
    return r;
}
#endif
