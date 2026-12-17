#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s32 unk10;
} Unk80106490;

extern Unk80106490 *D_80106490;

/* func_800DD520_ovl1 - name: menuPageOfKey(key, x, y, flags)
 *
 * As func_800DD490_ovl1, matching the key alone and setting the flags too.
 */
Unk80106490 *func_800DD520_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Unk80106490 *p;
    s32 i;

    for (i = 0, p = D_80106490; i < 0x40; i++, p++) {
        if (p->unk8 == arg0) {
            p->unk10 = arg3;
            p->unkC = arg1;
            p->unkE = arg2;
            return p;
        }
    }
    for (i = 0, p = D_80106490; i < 0x40; i++, p++) {
        if (p->unk8 == 0) {
            p->unk8 = arg0;
            p->unk10 = arg3;
            p->unkC = arg1;
            p->unkE = arg2;
            return p;
        }
    }
    return NULL;
}
