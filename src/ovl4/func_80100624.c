#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern void *D_8015A6F0;
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_800FCEB4(s32, ...);
s32 func_800EC698(void *, s32, s32);
s32 func_80130878(void *, s32);
s32 func_8012F848(void *, s32, s32);
s32 func_8012C928(void *, s32, s32, s32);
#endif
s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
s32 func_800EB6D4(void *, s32);
#endif
s32 func_800EB970(void *, void *, s32, s32 *, s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

void func_8010FCDC(void *arg0);

s32 func_801109D8(void *arg0);

void func_80100624(void) {
    switch (F(D_8015A6F0, s32, 4)) {
    case 0:
        if (F(D_8015A6F0, s32, 0x48) == 0xF) {
            F(D_8015A6F0, s16, 0xC) = 0x4000;
            F(D_8015A6F0, s32, 4) = F(D_8015A6F0, s32, 4) + 1;
            return;
        }
        F(D_8015A6F0, s16, 0x86) = 0;
        func_800FCEB4(0);
        return;
    case 1:
        if (F(D_8015A6F0, s32, 0x24) == 9) {
            F(D_8015A6F0, s32, 4) = 2;
            return;
        }
        F(D_8015A6F0, s16, 0x86) = 0;
        func_800FCEB4(0);
        return;
    case 2:
        if (F(D_8015A6F0, s32, 0x24) != 9) {
            func_800FCEB4(F(D_8015A6F0, s16, 0x86));
        }
        return;
    }
}

