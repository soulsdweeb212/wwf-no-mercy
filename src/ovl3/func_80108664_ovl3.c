#include "common.h"

typedef struct Obj {
    char pad0[0x120];
    s32 unk120;
    char pad124[4];
} Obj;                                  /* 0x128 */

extern Obj *D_80155628;

/* the first free entry, or NULL */
Obj *func_80108664_ovl3(void) {
    s32 i = 0;
    Obj *obj = D_80155628;


    Obj *found;

    do {
        if (obj->unk120 == 0) {
            found = obj;
            goto end;
        }
        i++;
        obj++;
    } while (i < 0x60);
    found = NULL;
end:
    return found;
}
