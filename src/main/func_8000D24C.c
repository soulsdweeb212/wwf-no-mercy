#include "common.h"

#ifndef TARGET_PC /* on PC, the record is port.h's WorkBlock */
typedef struct Obj {
    s32 unk0;
    char pad4[0x28];
    s16 unk2C;
    s16 unk2E;
    s32 unk30;
} Obj;
#endif

#ifdef TARGET_PC
/* PC: vertices is an address, an s32 on the N64: arg3 vertices of 16 bytes are skipped. port_decls.h declares the
 * record parameters void *, because each file reads the records through views of its own. */
void func_8000D24C(void *block, void *vertices, s16 arg2, s16 arg3) {
    WorkBlock *obj = block;

    obj->vtxCount = arg2;
    obj->key = 1;
    obj->firstVtx = arg3;
    obj->vtx = arg2 != 0 ? (u8 *)vertices + arg3 * 16 : NULL;
}
#else
void func_8000D24C(Obj *obj, s32 arg1, s16 arg2, s16 arg3) {
    obj->unk2C = arg2;
    obj->unk0 = 1;
    obj->unk2E = arg3;
    if ((arg2 << 0x10) != 0) {
        obj->unk30 = arg1 + ((arg3 << 0x10) >> 0xC);
        return;
    }
    obj->unk30 = 0;
}
#endif
