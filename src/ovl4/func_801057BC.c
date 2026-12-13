#include "common.h"

typedef struct Brain {
    char pad0[4];
    s32 unk4;
    char pad8[0x10];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0xA];
    s16 unk56;
} Brain;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
} Man;

extern Man *D_80159618;
extern Brain *D_8015A6F0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
void func_800FCEB4(s32, s32);
#endif

void func_801057BC(void) {
    s32 step;

    step = D_8015A6F0->unk4;
    switch (step) {
    case 0:
        D_8015A6F0->unk18 = 0x96;
        D_8015A6F0->unk4++;
        break;
    case 1:
        if (D_8015A6F0->unk48 == 0x10 || D_8015A6F0->unk24 != step || D_8015A6F0->unk56 != D_80159618->unk14 || --D_8015A6F0->unk18 < 0) {
#ifdef TARGET_PC /* on PC, only the argument that func_800FCEB4 reads: it writes a1 before it reads it */
            func_800FCEB4(0);
#else
            func_800FCEB4(0, step);
#endif
        }
        break;
    }
}
