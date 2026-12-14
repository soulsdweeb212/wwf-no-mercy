#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode. The two fields, s32 on the N64, hold the addresses of heap blocks. */
typedef SceneNode Obj;
#define unkC vtx
#define unk10 dl
#else
typedef struct Obj {
    char pad0[0xC];
    s32 unkC;
    s32 unk10;
} Obj;
#endif

void func_8000093C(void *);

void func_80022098(Obj *obj) {
    func_8000093C(obj->unkC);
    obj->unkC = 0;
    func_8000093C(obj->unk10);
    obj->unk10 = 0;
}
