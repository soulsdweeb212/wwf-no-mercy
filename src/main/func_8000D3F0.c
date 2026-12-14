#include "common.h"

#ifndef TARGET_PC /* on PC, the record is port.h's SceneNode */
typedef struct Obj {
    char pad0[0x10];
    s32 unk10;
} Obj;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. arg1 is the address of a display list, an s32 on the N64. */
void func_8000D3F0(void *node, void *arg1) {
    ((SceneNode *)node)->dl = arg1;
}
#else
void func_8000D3F0(Obj *obj, s32 arg1) {
    obj->unk10 = arg1;
}
#endif
