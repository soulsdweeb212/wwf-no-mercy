#include "common.h"

typedef struct Looks {
    char pad0[0x34];
    s32 unk34;
} Looks;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x8];
    s32 unk20;
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x4];
    s32 unk34;
    char pad38[0x48];
    u16 unk80;
    u16 unk82;
    char pad84[0x2];
    u16 unk86;
    char pad88[0x2];
    u16 unk8A;
    char pad8C[0x5D];
    u8 unkE9;
    char padEA[0x2];
    u8 unkEC;
    char padED[0x2];
    u8 unkEF;
    char padF0[0x1C];
    s32 unk10C;
    char pad110[0x1A8];
    f32 unk2B8;
    char pad2BC[0x28];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x70];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[0x8];
    u16 unk20;
    char pad22[0x2];
    u16 unk24;
    char pad26[0x6];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    SLOT_OF(Man) unk34;
} Task;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EB77C(Man *, s32, Man *, s32);
s32 func_800EB970(Man *, Man *, f32, s32 *, s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

/* button 0x20: TRUE when it started a new state */
s32 func_8013EB58(Task *arg0) {
    Man *own = SLOT_PTR(Man, arg0->unk2C);
    Man *opp = SLOT_PTR(Man, arg0->unk30);

    if (arg0->unk20 & 0x20) {
        if (own->unkEF & 1) {
            func_800EB6D4(own, 0x8B);
            return 1;
        }
        if ((SLOT_PTR(Looks, own->unk2E4)->unk34 & 0x700000) && (own->unk82 & opp->unk82 & 1) && (opp->unk80 & 0x20) && (opp->unk86 & 0x20)
            && (u32)(func_8012E0DC(func_8012E294(opp->unk10C, own->unk24)) - 0x71) >= 0x71F) {
            func_800EB6D4(own, 0x1D);
            return 1;
        }
        if (opp->unk14 == 0x32 && (own->unk82 & opp->unk82 & 0x3C5) && own->unk2B8 < 85.0) {
            func_800EB77C(own, 0x97, opp, 0x98);
            return 1;
        }
        if (!(own->unkE9 & 3) && (own->unk82 & opp->unk82 & 0x3C5)) {
            if (opp->unk80 & 8) {
                if (!(opp->unk80 & 1) && func_800EB970(own, opp, 100.0f, NULL, 0)) {
                    own->unk8A &= ~8;
                    func_800EB77C(own, 0x42, opp, 0x43);
                    return 1;
                }
            }
        }
        if (own->unk82 & opp->unk82 & 1) {
            if ((opp->unkEC & 1) && !(opp->unkEC & 2) && own->unk2B8 < 120.0) {
                func_800EB77C(own, 0x3C, opp, 0x3D);
                return 1;
            }
            if ((opp->unkEC & 8) && own->unk2B8 < 120.0) {
                func_800EB77C(own, 0x40, opp, 0x41);
                return 1;
            }
        }
        if ((own->unk82 & 0x3C5) && !(own->unkE9 & 1)) {
            func_800EB6D4(own, 0x6B);
            return 1;
        }
        if (own->unk82 & 2) {
            func_800EB6D4(own, 9);
            return 1;
        }
    }
    return 0;
}
