#include "common.h"

typedef struct Man { /* 0x358 bytes */
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[8];
    s32 unk24;
    u8 pad28[0x38];
    s32 unk60;
    u8 pad64[0x1C];
    u16 unk80;
    u16 unk82;
    u8 pad84[6];
    u16 unk8A;
    u8 pad8C[8];
    u16 unk94;
    u8 pad96[2];
    u16 unk98;
    u8 pad9A[4];
    s16 unk9E;
    u8 padA0[0x18];
    s16 unkB8;
    u8 padBA[2];
    s16 unkBC;
    u8 padBE[0x10];
    s16 unkCE;
    u8 padD0[0x19];
    u8 unkE9;
    u8 padEA[7];
    u8 unkF1;
    u8 padF2[0x256];
    SLOT_OF(void) unk348;
    u8 pad34C[0xC];
} Man;

typedef struct Task {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[8];
    u16 unk20;
    u16 unk22;
    u8 pad24[8];
    SLOT_OF(Man) unk2C;
} Task;

extern s32 D_800A9950;
extern void *D_8014D3B0[];
extern Man D_80159990[];
extern u8 D_8016B599;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0, func_800EB6D4 and func_800EBA84 */
void func_800173C0(s32);
void func_800EB6D4(Man *, s32);
s32 func_800EBA84(Man *, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC484 */
s32 func_800EC484(Man *, u16);
#endif
s32 func_800EEC9C(Task *);
void func_8011CF14(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
void func_8011D100(Man *, s32);
#endif
s32 func_801203D0(Man *);
u16 func_80131E08(Task *, u16, s32);
s32 func_80137E74(Man *);
void func_80137FD0(Man *);
s32 func_8013D630(Task *);
s32 func_8013D8BC(Task *);
s32 func_8013DA8C(Task *);
s32 func_8013E108(Task *);
s32 func_8013E280(Task *);
s32 func_8013E4C4(Task *);
s32 func_8013E798(Task *);
s32 func_8013E9C4(Task *);
s32 func_8013EB58(Task *);
s32 func_8013EE00(Task *);
s32 func_8013F538(Task *);
s32 func_8013F5D4(Task *);
s32 func_8013F60C(Task *);
void func_80141880(Man *, s32);
s32 func_80142E80(Task *);
s32 func_80143060(Task *);

/* state 1: standing and walking */
void func_800E5EB8(Task *arg0) {
    s32 i;

    SLOT_PTR(Man, arg0->unk2C)->unk8A |= 0x100;
    if (D_8016B599 & 0x40) {
        if (SLOT_PTR(Man, arg0->unk2C)->unk94 & 4) {
            if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) {
                SLOT_PTR(Man, arg0->unk2C)->unk348 = PTR_SLOT(D_8014D3B0[SLOT_PTR(Man, arg0->unk2C)->unk60]);
                func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x6F);
            } else {
                func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x1B);
            }
        } else if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 0x3C7) {
            if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 0x3C5) {
                func_800EBA84(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unk24, 0x155, 0x200);
            }
            func_80131E08(arg0, 0, 2);
        } else {
            func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0xC7);
        }
        return;
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unk94 & 1) {
        SLOT_PTR(Man, arg0->unk2C)->unk94 |= 2;
    }
    if (func_800EC484(SLOT_PTR(Man, arg0->unk2C), arg0->unk22)) {
        return;
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unk94 & 1) {
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 1) {
            func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
            func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x96);
            return;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) {
            SLOT_PTR(Man, arg0->unk2C)->unk348 = PTR_SLOT(D_8014D3B0[SLOT_PTR(Man, arg0->unk2C)->unk60]);
            func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x6E);
            return;
        }
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unkF1 & 0x10) {
        SLOT_PTR(Man, arg0->unk2C)->unkF1 &= ~0x10;
        for (i = 0; i < 4; i++) {
            if (i == SLOT_PTR(Man, arg0->unk2C)->unk9E) {
                continue;
            }
            if (!(D_80159990[i].unk82 & 4)) {
                break;
            }
            if (!(D_80159990[i].unk94 & 1)) {
                break;
            }
            if (D_80159990[i].unkF1 & 1) {
                break;
            }
            if (D_80159990[i].unk14 == 0xA3) {
                break;
            }
        }
        if (i >= 4) {
            SLOT_PTR(Man, arg0->unk2C)->unk94 |= 0x100;
            func_800173C0(1);
            return;
        }
    }
    if (func_80137E74(SLOT_PTR(Man, arg0->unk2C))) {
        func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x92);
        return;
    }
    if ((SLOT_PTR(Man, arg0->unk2C)->unkE9 & 3) && !func_801203D0(SLOT_PTR(Man, arg0->unk2C))) {
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 1) {
            func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0xA4);
            return;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) {
            SLOT_PTR(Man, arg0->unk2C)->unk348 = PTR_SLOT(D_8014D3B0[SLOT_PTR(Man, arg0->unk2C)->unk60]);
            func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x6E);
            return;
        }
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unkF1 & 1) {
        arg0->unk20 = 0;
        arg0->unk22 = 0;
        arg0->unk14 = 0;
    }
    if ((D_800A9950 & 0x400) && (SLOT_PTR(Man, arg0->unk2C)->unk82 & 4) && !(SLOT_PTR(Man, arg0->unk2C)->unk94 & 1)) {
        SLOT_PTR(Man, arg0->unk2C)->unk80 |= 1;
        SLOT_PTR(Man, arg0->unk2C)->unk94 |= 0x10;
        arg0->unk20 = 0;
        arg0->unk22 = 0;
        arg0->unk14 = 0;
    }
    SLOT_PTR(Man, arg0->unk2C)->unkCE = 0;
    SLOT_PTR(Man, arg0->unk2C)->unkB8 = 0;
    SLOT_PTR(Man, arg0->unk2C)->unk10 = -1;
    SLOT_PTR(Man, arg0->unk2C)->unkBC = -1;
    if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 0x3E5) {
        func_800EBA84(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unk24, 0x155, 0x200);
    }
    func_8011CF14(SLOT_PTR(Man, arg0->unk2C), 1);
    func_8011D100(SLOT_PTR(Man, arg0->unk2C), 1);
    func_80137FD0(SLOT_PTR(Man, arg0->unk2C));
    SLOT_PTR(Man, arg0->unk2C)->unk98 = func_80131E08(arg0, arg0->unk20, 2);
    if (func_8013D8BC(arg0)) {
        return;
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unk98 != 0) {
        if (func_8013E280(arg0)) {
            return;
        }
        if (func_8013D630(arg0)) {
            return;
        }
        if (func_8013DA8C(arg0)) {
            return;
        }
        if (func_80142E80(arg0)) {
            return;
        }
        if (func_80143060(arg0)) {
            return;
        }
        if (func_800EEC9C(arg0)) {
            return;
        }
    }
    if (func_8013E108(arg0)) {
        return;
    }
    if (func_8013E9C4(arg0)) {
        return;
    }
    if (func_8013E798(arg0)) {
        return;
    }
    if (func_8013E4C4(arg0)) {
        return;
    }
    if (func_8013EB58(arg0)) {
        return;
    }
    if (func_8013EE00(arg0)) {
        return;
    }
    if (func_8013F5D4(arg0)) {
        return;
    }
    if (func_8013F60C(arg0)) {
        return;
    }
    func_8013F538(arg0);
}
