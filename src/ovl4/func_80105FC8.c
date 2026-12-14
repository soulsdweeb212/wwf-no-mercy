#include "common.h"

typedef struct { char pad0[4]; s32 unk4; char pad8[4]; u16 unkC; u16 unkE; char pad10[0x14]; s32 unk24; char pad28[0x20]; s32 unk48; char pad4C[8]; s16 unk54; } State8015A6F0;
typedef struct { char pad0[0x38]; s32 unk38; } Sub2E4;
typedef struct { char pad0[0xEE]; u8 unkEE; char padEF[0x1F5]; SLOT_OF(Sub2E4) unk2E4; } Obj8016B8E8;
typedef struct { char pad0[0x82]; u16 unk82; } Obj80159618;
void func_800FCEB4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
f32 func_800FD5FC(s32, void *);
#endif
s32 func_80106210(void);
void func_8010A084(void);
extern u16 D_8014D220[];
extern f64 D_801501E8;
extern Obj80159618 *D_80159618;
extern char D_80159674[];
extern State8015A6F0 *D_8015A6F0;
extern Obj8016B8E8 *D_8016B8E8;
extern s8 D_8016B9CE;

void func_80105FC8(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        if ((D_80159618->unk82 & 4) && D_8015A6F0->unk48 != 0x30) {
            if (SLOT_PTR(Sub2E4, D_8016B8E8->unk2E4)->unk38 & 4) {
                if (func_80106210() == 0) {
                    func_800FCEB4(0);
                }
                return;
            }
            if (func_800FD5FC(D_8015A6F0->unk54, D_80159674) > D_801501E8) {
                D_8015A6F0->unk4++;
                return;
            }
            D_8015A6F0->unkC = D_8014D220[D_8015A6F0->unk54];
            return;
        }
        func_800FCEB4(0);
        return;
    case 1:
        D_8015A6F0->unkC = 4;
        D_8015A6F0->unk4++;
        return;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 2:
            D_8015A6F0->unkC = 0x8000;
            return;
        case 0x1A:
            D_8015A6F0->unk4++;
            return;
        case 4:
            D_8015A6F0->unk4 = 4;
            return;
        }
        func_800FCEB4(0);
        return;
    case 3:
        if (D_8015A6F0->unk24 == 0x1A) {
            return;
        }
        func_800FCEB4(0);
        return;
    case 4:
        switch (D_8015A6F0->unk24) {
        case 4:
            return;
        case 2:
            D_8015A6F0->unkC = 0x10;
            D_8015A6F0->unkE = 0x10;
            return;
        case 5:
            if (D_8016B9CE != 2 && !(D_8016B8E8->unkEE & 2)) {
                func_8010A084();
            }
            return;
        case 0x2B:
            return;
        }
        func_800FCEB4(0);
    }
}
