#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's ModelPool, whose addresses take 8 bytes each. */
typedef struct Obj {
    char pad0[offsetof(ModelPool, vtxUsed)];
    s16 unk6;
    char pad8[offsetof(ModelPool, cmdUsed) - offsetof(ModelPool, vtxUsed) - 2];
    s16 unkE;
} Obj;
_Static_assert(offsetof(Obj, unkE) == offsetof(ModelPool, cmdUsed), "Obj's layout");
#else
typedef struct Obj {
    char pad0[6];
    s16 unk6;
    char pad8[6];
    s16 unkE;
} Obj;
#endif

void func_8001092C(Obj *obj) {
    obj->unk6 = 0;
    obj->unkE = 0;
}
