#include "common.h"

typedef struct Obj {
    u8 unk0;
    char pad1[3];
#ifdef TARGET_PC
    /* PC: the three are addresses; the record is port_decls.h's MeshPart. */
    void *unk4;
    void *unk8;
    void *unkC;
} Obj;
_Static_assert(sizeof(Obj) == sizeof(MeshPart), "Obj's layout");
#else
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Obj;
#endif

void func_8000093C(void *);

void func_8000D610(Obj *obj) {
    if (obj->unk0 != 0) {
        obj->unk0 = 0;
        if (obj->unk4 != 0) {
            if (obj->unkC == 0) {
                func_8000093C(obj->unk4);
            }
            obj->unk4 = 0;
        }
        if (obj->unk8 != 0) {
            if (obj->unkC == 0) {
                func_8000093C(obj->unk8);
            }
            obj->unk8 = 0;
        }
        obj->unkC = 0;
    }
}
