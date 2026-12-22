#include "common.h"

#ifdef TARGET_PC
/* PC: the draw nodes are port_decls.h's MenuDrawNode, and port_decls.h declares D_80155628. */
typedef MenuDrawNode Obj;
#else
typedef struct Obj {
    char pad0[0x120];
    s32 unk120;
    char pad124[4];
} Obj;                                  /* 0x128 */

extern Obj *D_80155628;
#endif

/* the first free entry, or NULL */
Obj *func_80108664_ovl3(void) {
    s32 i = 0;
    Obj *obj = D_80155628;

    do {
        if (obj->unk120 != 0) {
            i++;
            obj++;
        } else {
            return obj;
        }
    } while (i < 0x60);
    return NULL;
}
