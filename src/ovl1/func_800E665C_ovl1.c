#include "common.h"

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[0x2E];
} Unk800A3EB0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78(u16);
#endif
void func_800E37D4_ovl1();
extern Unk800A3EB0 D_800A3EB0[];

void func_800E665C_ovl1(s32 arg0, u16 arg1, s32 arg2, u16 arg3, u8 arg4) {
    Unk800A3EB0 *p = &D_800A3EB0[arg0];

    p->unk2 = func_8000AE78(arg1);
    p->unk3 = func_8000AE78(arg3);
    p->unk4 = arg2;
    p->unk5 = arg4;
    func_800E37D4_ovl1();
}
