#include "common.h"

typedef struct Obj {
    s32 unk0;
    char pad4[0x28];
    s16 unk2C;
    s16 unk2E;
    s32 unk30;
} Obj;

#ifdef TARGET_PC
/* PC: vertices is an address, an s32 on the N64, and so is unk30. port_decls.h declares the record parameters void *,
 * because each file reads the records through views of its own. */
void func_8000D24C(void *block, void *vertices, s16 arg2, s16 arg3) {
    Obj *obj = block;
    u8 *arg1 = vertices;
#else
void func_8000D24C(Obj *obj, s32 arg1, s16 arg2, s16 arg3) {
#endif
    obj->unk2C = arg2;
    obj->unk0 = 1;
    obj->unk2E = arg3;
    if ((arg2 << 0x10) != 0) {
        obj->unk30 = arg1 + ((arg3 << 0x10) >> 0xC);
        return;
    }
    obj->unk30 = 0;
}
