#include "common.h"

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Obj;

#ifdef TARGET_PC
/* PC: the parameters are the floats whose bits the N64 version's s32 parameters receive. */
void func_8000E6C0(void *obj, f32 arg1, f32 arg2, f32 arg3) {
    f32 *v = obj;

    v[0] = arg1;
    v[1] = arg2;
    v[2] = arg3;
}
#else
void func_8000E6C0(Obj *obj, s32 arg1, s32 arg2, s32 arg3) {
    obj->unk0 = arg1;
    obj->unk4 = arg2;
    obj->unk8 = arg3;
}
#endif
