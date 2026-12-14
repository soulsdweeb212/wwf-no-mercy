#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x34];
    s32 unk4C;
    char pad50[0x10];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[6];
    u16 unk8A;
    char pad8C[0xC];
    u16 unk98;
    char pad9A[6];
    s16 unkA0;
    char padA2[0x2A];
    s16 unkCC;
    char padCE[0x28A];
} Man;                                  /* 0x358 */
typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
} Task;
extern Man D_80159990[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_80131DC8 */
void func_800EB6D4(Man *, s32);
s32 func_80131DC8(Man *, u16);
#endif
s32 func_8013D9FC(Man *);

s32 func_8013D8BC(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 dir;
    s32 side;
    s32 i;

    if (man->unk82 & 2) {
        dir = func_80131DC8(man, man->unk98);
        if (dir != 0 && (arg0->unk20 & man->unk98) && func_8013D9FC(man)) {
            if (++man->unk4C < 9) {
                return 0;
            }
            side = man->unk60;
            if (dir == 1) {
                side = (side - 1) & 3;
            }
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkA0 != -1 && D_80159990[i].unk14 == 2 && D_80159990[i].unkCC == side) {
                    return 0;
                }
            }
            man->unk8A &= 0xFFFB;
            if (dir == 1) {
                man->unk8A |= 4;
            }
            man->unkCC = side;
            man->unk4C = 0;
            func_800EB6D4(man, 2);
            return 1;
        }
    }
    man->unk4C = 0;
    return 0;
}
