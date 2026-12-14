#include "common.h"

#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle, and the type it stands for needs a name */
typedef f32 S8C[2];
#endif
typedef struct S {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[6];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    char pad64[0x28];
#ifdef TARGET_PC
    u32 unk8C;
#else
    f32 (*unk8C)[2];
#endif
    char pad90[0xC];
    s32 unk9C;
    f32 unkA0;
} S;
typedef struct T {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x4C];
    u32 unk68;
    char pad6C[0xB4];
    f32 unk120;
    char pad124[4];
    f32 unk128;
} T;
typedef struct E {
    char pad0[0x80];
    u16 unk80;
    char pad82[0x2D6];
} E;
extern S *D_8015A6F0;
extern T *D_8016B8E8;
extern E *D_8016B8EC;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_8016AE10. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016B250 (*(s32 *)(D_8016AE10 + 0x440))
#define D_8016B28C (*(f32 *)(D_8016AE10 + 0x47C))
#define D_8016B294 (*(f32 *)(D_8016AE10 + 0x484))
#else
extern s32 D_8016B250;
extern f32 D_8016B28C, D_8016B294;
#endif
extern f32 D_80145F94[];
extern f64 D_80150720, D_80150728, D_80150730, D_80150738;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C */
f32 func_8012ED0C(f32, f32);
#endif
f32 func_8012E0F0(f32);
s32 func_8012E040(s32);
u16 func_800FE7C8(s32, s32, s32 *);
void func_800FCEB4(s32);

void func_8010D93C(void) {
    s32 sp10;
    s32 v;
    f32 fs0, fs1;
    u32 idx;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (func_8012ED0C(D_8016B28C - D_8016B8E8->unk120, D_8016B294 - D_8016B8E8->unk128) < 200.0f) {
            D_8015A6F0->unk9C = func_8012E040(D_80145F94[D_8015A6F0->unk1C] * 10.0f) != 0;
        } else {
            D_8015A6F0->unk9C = 1;
        }
        D_8015A6F0->unk4 = D_8015A6F0->unk9C ? 2 : 1;
        D_8015A6F0->unk10 = func_800FE7C8(2, 2, &sp10);
        D_8015A6F0->unkA0 = SLOT_PTR(S8C, D_8015A6F0->unk8C)[sp10][0];
        D_8015A6F0->unk18 = 0x3C;
        return;
    case 1:
        v = D_8015A6F0->unk24;
        if (v != 1) {
            if (v <= 0) { func_800FCEB4(0); return; }
            if (v >= 0x32) { func_800FCEB4(0); return; }
            if (v < 0x30) { func_800FCEB4(0); return; }
        }
        if (D_8016B250 != -1) { func_800FCEB4(0); return; }
        fs0 = D_8016B28C - D_8016B8E8->unk120;
        fs1 = D_8016B294 - D_8016B8E8->unk128;
        if ((f64)func_8012ED0C(fs0, fs1) < D_80150720) { func_800FCEB4(9); return; }
        if ((f64)func_8012E0F0(fs0) > D_80150728) {
            if (fs0 < 0.0f) D_8015A6F0->unkC |= 0x200;
            else D_8015A6F0->unkC |= 0x100;
        }
        if ((f64)func_8012E0F0(fs1) > D_80150730) {
            if (fs1 < 0.0f) D_8015A6F0->unkC |= 0x400;
            else D_8015A6F0->unkC |= 0x800;
        }
        idx = D_8016B8E8->unk68;
        if (idx < 0x64) {
            if (D_8016B8EC[idx].unk80 & 0x18) {
                D_8015A6F0->unkC |= 4;
                return;
            }
            func_800FCEB4(0);
        }
        return;
    case 2:
        D_8015A6F0->unk18 = D_8015A6F0->unk18 - 1;
        if (D_8015A6F0->unk18 < 0) {
            D_8015A6F0->unkC = 4;
            D_8015A6F0->unk4 = 3;
            return;
        }
        if (D_8015A6F0->unk24 != 1) { func_800FCEB4(0); return; }
        if (D_8016B250 != -1) { func_800FCEB4(0); return; }
        if (func_8012ED0C(D_8016B28C - D_8016B8E8->unk120, D_8016B294 - D_8016B8E8->unk128) > 200.0f) {
            D_8015A6F0->unkC = 4;
            D_8015A6F0->unk4 = D_8015A6F0->unk4 + 1;
            return;
        }
        if (D_8016B8E8->unk120 < 0.0f) D_8015A6F0->unkC |= 0x200;
        else D_8015A6F0->unkC |= 0x100;
        if (D_8016B8E8->unk128 < 0.0f) D_8015A6F0->unkC |= 0x400;
        else D_8015A6F0->unkC |= 0x800;
        idx = D_8016B8E8->unk68;
        if (idx < 0x64) {
            if (D_8016B8EC[idx].unk80 & 0x18) {
                D_8015A6F0->unkC |= 4;
                return;
            }
            func_800FCEB4(0);
        }
        return;
    case 3:
        v = D_8015A6F0->unk24;
        switch (v) {
        case 2:
            if (D_8016B8E8->unk18 == v) {
                if ((f64)D_8015A6F0->unk60 < D_80150738 && func_8012E040(D_8015A6F0->unk20) != 0) {
                    switch (D_8015A6F0->unk48) {
                    case 8:
                    case 0xB:
                        D_8015A6F0->unkC = 0x20;
                        return;
                    }
                }
                D_8015A6F0->unkC = D_8015A6F0->unk10;
                D_8015A6F0->unkE = D_8015A6F0->unk10;
            }
            return;
        case 4:
            func_800FCEB4(0x77);
            return;
        case 5:
        case 8:
            return;
        default:
            func_800FCEB4(0);
            return;
        }
    default:
        func_800FCEB4(0);
        return;
    }
}
