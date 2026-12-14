#include "common.h"

typedef struct WSub {
    u8 pad0[0x3C];
    union {
        u32 w;
        u16 h;
    } flags;
} WSub;
typedef struct W {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x8A - 0x18];
    u16 unk8A;
    u8 pad8C[0x9E - 0x8C];
    s16 unk9E;
    u8 padA0[0xEE - 0xA0];
    u8 unkEE;
    u8 padEF[0x2E4 - 0xEF];
    SLOT_OF(WSub) unk2E4;
} W;
typedef struct St {
    s32 unk0;
    s32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[0x48 - 0xE];
    s32 unk48;
    u8 pad4C[0x82 - 0x4C];
    u16 unk82;
    u8 pad84[2];
    s16 unk86;
} St;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern W *D_80159618;
extern s8 D_8016B718[];
void func_800FCEB4(s32);
s32 func_800FD694(W *, W *);
s32 func_8012E040(s32);

void func_800FDA7C(void) {
    s32 state;
    u16 flags;

    switch (D_8015A6F0->unk4) {
    case 0:
        switch (D_8015A6F0->unk48) {
        case 0x10:
            if ((D_8015A6F0->unk82 & 0x101) && (D_8016B8E8->unkEE & 4)) {
                if (func_800FD694(D_8016B8E8, D_80159618)) {
                    break;
                }
                flags = SLOT_PTR(WSub, D_8016B8E8->unk2E4)->flags.h;
                if (!(flags & 2) && (flags & 1)) {
                    D_8015A6F0->unk86 = D_8015A6F0->unk0;
                    func_800FCEB4(0x64);
                    return;
                }
            }
            if ((D_8015A6F0->unk82 & 8) && !func_800FD694(D_8016B8E8, D_80159618)) {
                func_800FCEB4(0);
                return;
            }
            break;
        case 0x14:
            if (D_8016B8E8->unkEE & 4) {
                if (D_80159618->unk8A & 1) {
#ifdef TARGET_PC
                    /* PC: the N64 reads the 16-bit number at +0x3C and the two bytes behind it as one number.
                     * 0x600000 and 0x200000 lie in its high half, the number at +0x3C: 0x60 and 0x20 there. */
                    if ((SLOT_PTR(WSub, D_8016B8E8->unk2E4)->flags.h & 0x60) == 0x20) {
#else
                    if ((SLOT_PTR(WSub, D_8016B8E8->unk2E4)->flags.w & 0x600000) == 0x200000) {
#endif
                        D_8015A6F0->unk86 = D_8015A6F0->unk0;
                        func_800FCEB4(0x5E);
                        return;
                    }
#ifdef TARGET_PC
                /* PC: as above: 0x60 and 0x40 of the 16-bit number at +0x3C. */
                } else if ((SLOT_PTR(WSub, D_8016B8E8->unk2E4)->flags.h & 0x60) == 0x40) {
#else
                } else if ((SLOT_PTR(WSub, D_8016B8E8->unk2E4)->flags.w & 0x600000) == 0x400000) {
#endif
                    D_8015A6F0->unk86 = D_8015A6F0->unk0;
                    func_800FCEB4(0x5E);
                    return;
                }
            } else if (!D_8016B718[D_8016B8E8->unk9E] && func_8012E040(0x96)) {
                D_8015A6F0->unk86 = D_8015A6F0->unk0;
                func_800FCEB4(0x5E);
                return;
            }
            break;
        }
        D_8015A6F0->unk4++;
        break;
    case 1:
        D_8015A6F0->unk86 = 0;
        D_8015A6F0->unkC = 0x8000;
        D_8015A6F0->unk4++;
        break;
    case 2:
        state = D_8016B8E8->unk14;
        switch (state) {
        case 0x50:
            D_8015A6F0->unkC = 0x8000;
            break;
        case 1:
            func_800FCEB4(1);
            D_8015A6F0->unk4 = state;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
