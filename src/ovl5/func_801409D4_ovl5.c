#include "common.h"

#ifdef TARGET_PC
/* PC: the objects are port_decls.h's LayerObjects. */
typedef LayerObject Obj;
#else
/* A 2D object (0x13C bytes) of the menus' scene. */
typedef struct Obj {
    struct Obj *unk0;
    struct Obj *unk4;
    u8 pad8[0x134];
} Obj;
#endif

Obj *func_80141D34_ovl5(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80140FB4_ovl5 and func_80141034_ovl5 */
s32 func_80140FB4_ovl5(Obj *, s32, s32, s32);
s32 func_80141034_ovl5(Obj *, s32, s32, s32);
#endif
extern Obj *D_8016CA20;
extern Obj *D_8016CA24[2];
extern Obj *D_8016CA2C;
extern Obj *D_8016CA30;
extern u8 D_8016CA34;

#ifdef TARGET_PC
/* PC: the values are as wide as a pointer, so that an address passes whole (port_decls.h). */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which) {
    s32 i;
    Obj *object;

    switch (which) {
    case 0:
        return func_80141034_ovl5(func_80141D34_ovl5(layer, n), op, value1, value2);
    case 1:
        object = func_80141D34_ovl5(layer, n);
        func_80140FB4_ovl5(object->child, op, value1, value2);
        return func_80141034_ovl5(object, op, value1, value2);
    case 2:
        return func_80140FB4_ovl5(func_80141D34_ovl5(layer, n)->child, op, value1, value2);
    case 3:
        return func_80140FB4_ovl5(func_80141D34_ovl5(layer, n), op, value1, value2);
    case 4:
        for (i = 0; i < 0x41; i++) {
            func_80141034_ovl5(&D_8016CA24[D_8016CA34][i], op, value1, value2);
        }
        return 0;
    case 5:
        for (i = 0; i < 0x41; i++) {
            func_80141034_ovl5(&D_8016CA24[D_8016CA34 ^ 1][i], op, value1, value2);
        }
        return 0;
    case 6:
        for (i = 0; i < 0x50; i++) {
            func_80141034_ovl5(&D_8016CA20[i], op, value1, value2);
        }
        return 0;
    case 7:
        for (i = 0; i < 0x19; i++) {
            func_80141034_ovl5(&D_8016CA2C[i], op, value1, value2);
        }
        return 0;
    case 8:
        for (i = 0; i < 3; i++) {
            func_80141034_ovl5(&D_8016CA30[i], op, value1, value2);
        }
        return 0;
    case 9:
        func_801409D4_ovl5(0, 0, op, value1, value2, 4);
        func_801409D4_ovl5(0, 0, op, value1, value2, 5);
        func_801409D4_ovl5(0, 0, op, value1, value2, 6);
        func_801409D4_ovl5(0, 0, op, value1, value2, 7);
        return 0;
    case 10:
        func_801409D4_ovl5(0, 0, op, value1, value2, 4);
        func_801409D4_ovl5(0, 0, op, value1, value2, 5);
        func_801409D4_ovl5(0, 0, op, value1, value2, 6);
        func_801409D4_ovl5(0, 0, op, value1, value2, 7);
        func_801409D4_ovl5(0, 0, op, value1, value2, 8);
        return 0;
    }
    return -1;
}
#else
/* Runs operation op on object n of a layer; `which` adds its children or takes whole layers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, s32 arg3, s32 arg4, s32 which) {
    s32 i;
    Obj *p;

    switch (which) {
    case 0:
        return func_80141034_ovl5(func_80141D34_ovl5(layer, n), op, arg3, arg4);
    case 1:
        p = func_80141D34_ovl5(layer, n);
        func_80140FB4_ovl5(p->unk0, op, arg3, arg4);
        return func_80141034_ovl5(p, op, arg3, arg4);
    case 2:
        return func_80140FB4_ovl5(func_80141D34_ovl5(layer, n)->unk0, op, arg3, arg4);
    case 3:
        return func_80140FB4_ovl5(func_80141D34_ovl5(layer, n), op, arg3, arg4);
    case 4:
        for (i = 0; i < 0x41; i++) {
            func_80141034_ovl5(&D_8016CA24[D_8016CA34][i], op, arg3, arg4);
        }
        return 0;
    case 5:
        for (i = 0; i < 0x41; i++) {
            func_80141034_ovl5(&D_8016CA24[D_8016CA34 ^ 1][i], op, arg3, arg4);
        }
        return 0;
    case 6:
        for (i = 0; i < 0x50; i++) {
            func_80141034_ovl5(&D_8016CA20[i], op, arg3, arg4);
        }
        return 0;
    case 7:
        for (i = 0; i < 0x19; i++) {
            func_80141034_ovl5(&D_8016CA2C[i], op, arg3, arg4);
        }
        return 0;
    case 8:
        for (i = 0; i < 3; i++) {
            func_80141034_ovl5(&D_8016CA30[i], op, arg3, arg4);
        }
        return 0;
    case 9:
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 4);
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 5);
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 6);
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 7);
        return 0;
    case 10:
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 4);
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 5);
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 6);
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 7);
        func_801409D4_ovl5(0, 0, op, arg3, arg4, 8);
        return 0;
    }
    return -1;
}
#endif
