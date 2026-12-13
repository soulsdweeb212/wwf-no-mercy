#include "common.h"

typedef struct Model {
    char pad0[0x20];
    s32 unk20;
    s32 unk24;
} Model;

void *func_8000BC10(u16);
void *func_8000BD18(u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000E784 */
void *func_8000E784(void *, s16);
#endif

void func_8000CA58(Model *model, s32 arg1, s32 arg2) {
    model->unk20 = func_8000BD18(arg1 & 0xFFFF);
    model->unk24 = func_8000BC10(arg2 & 0xFFFF);
    func_8000E784(model, 0);
}
