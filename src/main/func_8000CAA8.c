#include "common.h"

typedef struct Obj {
#ifdef TARGET_PC
    /* PC: the record is a model part (port.h's ModelPart); both fields are addresses. */
    char pad0[offsetof(ModelPart, tex)];
    void *unk20;
    void *unk24;
#else
    char pad0[0x20];
    s32 unk20;
    s32 unk24;
#endif
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000BDF0 */
void func_8000BDF0(s32);
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. */
void func_8000CAA8(void *part) {
    Obj *obj = part;
#else
void func_8000CAA8(Obj *obj) {
#endif
    if (obj->unk20 != 0) {
        func_8000BDF0(obj->unk20);
        obj->unk20 = 0;
    }
    if (obj->unk24 != 0) {
        func_8000BDF0(obj->unk24);
        obj->unk24 = 0;
    }
}
