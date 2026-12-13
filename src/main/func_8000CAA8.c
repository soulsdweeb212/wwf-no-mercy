#include "common.h"

typedef struct Obj {
    char pad0[0x20];
    s32 unk20;
    s32 unk24;
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000BDF0 */
void func_8000BDF0(s32);
#endif

void func_8000CAA8(Obj *obj) {
    if (obj->unk20 != 0) {
        func_8000BDF0(obj->unk20);
        obj->unk20 = 0;
    }
    if (obj->unk24 != 0) {
        func_8000BDF0(obj->unk24);
        obj->unk24 = 0;
    }
}
