#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 function is void, but nothing after its jal to func_8000A830 writes v0, so its callers
 * func_8010B130_ovl2 and func_8010B778_ovl2 read func_8000A830's result. The PC returns it. */
extern s32 D_800A4038[];
extern s32 D_800A8958[];

u8 *func_801089B4_ovl2(s32 index) {
    s32 id = D_800A4038[index];
    s32 costume = D_800A8958[index];
    u8 *record = func_8000A830(id, costume);
    return record;
}
#else
s32 func_8000A830(s32, s32);
extern s32 D_800A4038;
extern s32 D_800A8958;

void func_801089B4_ovl2(s32 arg0) {
    s32 offset;

    offset = arg0 * 4;
    func_8000A830(*(s32 *)((u8 *)&D_800A4038 + offset), *(s32 *)((u8 *)&D_800A8958 + offset));
}
#endif
