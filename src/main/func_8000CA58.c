#include "common.h"

typedef struct Model {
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
} Model;

void *func_8000BC10(u16);
void *func_8000BD18(u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000E784 */
void *func_8000E784(void *, s16);
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. */
void func_8000CA58(void *part, s32 arg1, s32 arg2) {
    Model *model = part;
#else
void func_8000CA58(Model *model, s32 arg1, s32 arg2) {
#endif
    model->unk20 = func_8000BD18(arg1 & 0xFFFF);
    model->unk24 = func_8000BC10(arg2 & 0xFFFF);
    func_8000E784(model, 0);
}
