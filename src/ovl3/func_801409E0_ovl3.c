#include "common.h"

typedef struct {
    u8 unk0[0x31];
    u8 unk31[0x1D];
} Info; /* 0x4E */

void bcopy(void *, void *, s32);
void func_8000B168(void);
void func_8000B1C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B834, func_8000B530 and func_8001AC44 */
void func_8000B834(s32, s32, Info *);
Info *func_8000B530(s32, s32);
void func_8001AC44(u8 *, u8 *);
#endif
u8 *func_800E6DDC_ovl1(s32);
extern Info *D_80106510;

void func_801409E0_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    u8 parts[0x3F];
    Info info;

    if (arg2 & 4) {
        func_8000B168();
#ifdef TARGET_PC
        /* PC: func_8000B834's definition takes the costume record as bytes (char *). */
        func_8000B834(arg1, arg2 & 3, (char *)&info);
#else
        func_8000B834(arg1, arg2 & 3, &info);
#endif
        func_8000B1C4();
    } else {
        bcopy(func_8000B530(arg1, arg2), &info, 0x4E);
    }
    func_8001AC44(D_80106510->unk31, parts);
    bcopy(parts, func_800E6DDC_ovl1(arg0), 0x3F);
}
