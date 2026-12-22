#include "common.h"

#ifdef TARGET_PC
/* PC: the entry is port_decls.h's MenuEntry (its unk74 and unk76 lie behind its four addresses, at +0x88 on the PC);
 * overlay 1's func_800E9C50_ovl1 and overlay 3's callers pass one. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 unk0[0x4C];
    s8 unk4C;
    u8 unk4D[0x27];
    s16 unk74;
    s16 unk76;
} Part;
#endif

void func_80141284_ovl3(Part *arg0, s32 arg1, s32 arg2) {
    if (arg2 < arg1) {
        arg0->unk4C = arg2;
        arg0->unk74 = 0;
    } else if (arg0->unk76 - arg1 < arg2) {
        arg0->unk74 = arg0->unk76 - arg1;
        arg0->unk4C = arg2 - (arg0->unk76 - arg1);
    } else {
        arg0->unk4C = 0;
        arg0->unk74 = arg2;
    }
}
