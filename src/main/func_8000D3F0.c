#include "common.h"

typedef struct Obj {
    char pad0[0x10];
    s32 unk10;
} Obj;

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. arg1 is the address of a display list, an s32 on the N64, and so is unk10. */
void func_8000D3F0(void *node, void *arg1) {
    Obj *obj = node;
#else
void func_8000D3F0(Obj *obj, s32 arg1) {
#endif
    obj->unk10 = arg1;
}
