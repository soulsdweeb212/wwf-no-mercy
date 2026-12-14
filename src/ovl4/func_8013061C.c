#include "common.h"

extern s8 D_8014DB28[];
s32 func_8013061C(u8 *arg0, s32 arg1) {
#ifdef TARGET_PC
    s32 v = *(s32 *)((u8 *)SLOT_TO_PTR(*(u32 *)(arg0 + 0x2E4)) + 0x34); /* PC: the field at 0x2E4 holds a handle */
#else
    s32 v = *(s32 *)(*(u8 **)(arg0 + 0x2E4) + 0x34);
#endif
    s32 r = arg1;
    if (v & 0x3F8) {
        r = r & -((v & 8) == 0);
        if (v & 0x10) r = 1;
        if (v & 0x20) r = 2;
        if (v & 0x40) r = 3;
        if (v & 0x80) r = 4;
        if (v & 0x100) r = 5;
        if (v & 0x200) r = 6;
    } else r = 0;
    return r;
}
