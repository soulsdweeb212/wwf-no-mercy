#include "common.h"

typedef struct { u8 pad[0x26]; u16 a; u16 b; } SubE;
typedef struct ObjE_800FBE54 { u8 pad[0x348]; SLOT_OF(SubE) p; } ObjE;
s32 func_800FBE54(ObjE *o) {
    SubE *p = SLOT_PTR(SubE, o->p);
    if (p != 0 && (p->a & 0x800) && (p->b & 8)) {
        return 1;
    }
    return 0;
}
