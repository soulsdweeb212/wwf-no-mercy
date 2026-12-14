#include "common.h"

typedef struct SA {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[6];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x18];
    s16 unk40;
    s16 unk42;
    char pad44[4];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    char pad64[0x1E];
    u16 unk82;
} SA;
typedef struct SC { char pad0[6]; s8 unk6; } SC;
typedef struct SB {
    char pad0[8];
    s32 unk8;
    char padC[8];
    s32 unk14;
    char pad18[0x6A];
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    char padA0[0x4F];
    u8 unkEF;
    char padF0[0xC];
    f32 unkFC;
    char pad100[4];
    f32 unk104;
    char pad108[0x1DC];
    SLOT_OF(SC) unk2E4;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_80159618;
extern s32 D_800A9950;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern f64 D_80150740;
extern f64 D_80150748;
extern f64 D_80150750;
extern s16 D_80145FA8[];
extern u16 D_8014D218[];
extern u16 D_8014D258[];
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E198 and func_8012ED34 */
s32 func_8012ED34(f32, f32);
s32 func_8012E198(s32);
#endif
void func_800FCEB4(s32);

void func_8010DEF0(void) {
    s32 k;
    s32 v;

    if (D_800A9950 & 0x2000) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->unk4) {
    case 0:
        D_8015A6F0->unk4 = 1;
        return;
    case 1:
        switch (D_8015A6F0->unk24) {
        case 1:
        case 0x30:
        case 0x31:
            if ((u32)(D_8015A6F0->unk48 - 0x19) < 2) {
                func_800FCEB4(0);
                return;
            }
            if ((D_80159618->unk82 & 4) && D_8015A6F0->unk60 < D_80150740) {
                func_800FCEB4(0);
                return;
            }
            if (D_8015967C > D_80150748 || (D_8016B8E8->unk82 & 0x40)) {
                v = D_8015A6F0->unk40;
                if (v >= 0) {
                    if (v < 2) {
                        D_8015A6F0->unk10 = 0x100;
                    } else if (v < 4) {
                        D_8015A6F0->unk10 = 0x200;
                    }
                }
            } else {
                D_8015A6F0->unk10 = D_8014D218[D_8015A6F0->unk42];
            }
            D_8015A6F0->unkE = 0xA;
            D_8015A6F0->unkC = D_8015A6F0->unk10 | 8;
            return;
        case 0x32:
            D_8015A6F0->unk4 = 2;
            return;
        }
        break;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 1:
            if (D_8016B8E8->unkEF & 1) {
                D_8015A6F0->unk18 = 0;
                D_8015A6F0->unk4++;
                return;
            }
            if (func_8012E040(D_80145FA8[SLOT_PTR(SC, D_8016B8E8->unk2E4)->unk6])) {
                D_8015A6F0->unk4 = 1;
                return;
            }
            break;
        case 0x32:
            return;
        }
        break;
    case 3:
        if (--D_8015A6F0->unk18 <= 0) {
            D_8015A6F0->unk10 = D_8014D258[func_8012E198(func_8012ED34(D_8016B8E8->unkFC, D_8016B8E8->unk104))];
            D_8015A6F0->unk18 = 0x20;
        }
        if (D_8015A6F0->unk24 == 1) {
            D_8015A6F0->unkE = 2;
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            if (D_8016B8E8->unkEF & 1) {
                if (!(D_8016B8E8->unk82 & 4)) {
                    return;
                }
                if (D_80159618->unk8 != D_8016B8E8->unk9E) {
                    return;
                }
                k = D_8015A6F0->unk48;
                if ((u32)(k - 0x19) >= 2) {
                    if (!(D_8015A6F0->unk60 < D_80150750)) {
                        return;
                    }
                    if (D_80159618->unk14 != 0x20) {
                        if (!(D_8015A6F0->unk82 & 0x101)) {
                            return;
                        }
                        if (k == 0xB || k == 8) {
                            break;
                        }
                        return;
                    }
                }
            }
        }
        break;
    }
    func_800FCEB4(0);
}
