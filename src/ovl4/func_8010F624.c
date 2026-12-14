#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Looks {
    u8 pad0[0x34];
    s32 unk34;
} Looks;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    char pad0[0x10];
    s32 unk10;
    char pad14[0x4];
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    char pad82[0x4];
    u16 unk86;
    char pad88[0x1A];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0xA];
    s16 unkB2;
    char padB4[0x2];
    s16 unkB6;
    char padB8[0x4];
    s16 unkBC;
    char padBE[0xE];
    s16 unkCC;
    char padCE[0x1B];
    u8 unkE9;
    char padEA[0x4];
    u8 unkEE;
    u8 unkEF;
    u8 unkF0;
    char padF1[0x1B];
    s32 unk10C;
    char pad110[0x178];
    Vec3 unk288;
    char pad294[0x4];
    s32 unk298;
    char pad29C[0x48];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x70];
} Man;

typedef struct Task {
    char pad0[0x22];
    u16 unk22;
    char pad24[0x8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s32 D_8014D1D8[];
extern s32 D_8014D1E8[];
extern u16 D_8014D218[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
void func_801211F8(Man *, s32);
void func_800EC2B0(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 */
s32 func_801128C8(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
void func_800EB6D4(Man *, s32);
#endif
void func_8012F660(Task *, s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928, func_8012E13C and func_80131BD0 */
s32 func_8012E13C(s32, s32);
void func_80131BD0(Man *, Vec3 *);
u16 func_8012C928(Man *, f32, s32, s32);
#endif

void func_8010F624(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 anim;
    u16 hit;

    man->unk80 |= 0x20;
    man->unk10 = -1;
    switch (man->unk18) {
    case 0:
        if (man->unkEF & 1) {
            anim = func_80142E24(man) * 2 + 0x2EB7;
        } else {
            anim = 0x2EB1;
        }
        func_8012F848(man, anim, 1);
        man->unk10C = D_8014D1D8[man->unkCC];
        man->unkB6++;
        man->unkBC--;
        man->unk18++;
    case 1:
        func_801211F8(man, 0x800);
        func_800EC2B0(man);
        if (!(man->unkE9 & 1) && !(man->unkEF & 1) && (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x2000) && (man->unk86 & 0x20)) {
            if (!(man->unk86 & 0x280) && man->unkB6 == 1 && ((man->unkEE & 4) || !(SLOT_PTR(Man, arg0->unk30)->unkEE & 4)) &&
                man->unkA4 < 3 && (arg0->unk22 & 0xC030) && func_801128C8(man, 0, 3)) {
                if (!(arg0->unk22 & 0x8000)) {
                    func_8012F848(man, 0x2EB3, 1);
                    man->unk18 = 3;
                    return;
                }
                man->unk86 |= 0x200;
            }
        }
        if (man->unkA2 <= 0) {
            func_8012F848(man, man->unkA6 + 1, 1);
            man->unk10C = D_8014D1E8[man->unkCC];
            man->unk18++;
        }
        break;
    case 2:
        func_800EC2B0(man);
        if (man->unkA2 <= 0) {
            man->unkCC ^= 2;
            func_8012EAC4(man->unk10C, func_80131C40(man, 8), &man->unk288);
            man->unk86 &= ~0x80;
            if ((man->unk86 & 0x20) && !(man->unk86 & 0x200)) {
                if (man->unkB6 >= 2) {
                    func_800EB6D4(man, 1);
                    return;
                }
            } else {
                man->unk86 &= ~0x24;
                man->unk86 |= 3;
                if (man->unkBC < 0) {
                    man->unkBC = -1;
                }
                if (man->unkBC == 0) {
                    func_800EB6D4(man, 3);
                    man->unk18 = 3;
                    return;
                }
            }
            func_800EB6D4(man, 3);
            man->unk18 = 2;
            man->unkF0 &= ~2;
        }
        break;
    case 3:
        func_800EC2B0(man);
        if (man->unkA2 <= 0) {
            func_8012F848(man, 0x2EB4, 1);
            man->unk10C = D_8014D1E8[man->unkCC];
            man->unk18++;
        }
        break;
    case 4:
        func_800EC2B0(man);
        func_8012F660(arg0, 0x44);
        break;
    case 5:
        if (man->unkEF & 1) {
            anim = func_80142E24(man) + 0x2EC3;
        } else {
            anim = 0x2EB6;
        }
        func_8012F848(man, anim, 3);
        func_8012EAC4(D_8014D1D8[man->unkCC], func_80131C40(man, 8), &man->unk288);
        man->unk298 = func_8012E294(D_8014D1E8[man->unkCC], man->unk10C) / 6;
        man->unkB2 = 0;
        man->unk18++;
    case 6:
        if (++man->unkB2 < 7) {
            man->unk10C = func_8012E13C(man->unk10C, man->unk298);
        }
        func_80131BD0(man, &man->unk288);
        hit = func_8012C928(man, 1.0f, 0, 2);
        if (hit && (hit & D_8014D218[man->unkCC])) {
            anim = (man->unkEF & 1) ? -4 : -1;
            func_8012F848(man, man->unkA6 + anim, 3);
            man->unk10C = D_8014D1E8[man->unkCC];
            man->unkB6++;
            man->unk18++;
        }
        break;
    case 7:
        func_801211F8(man, 0x800);
        if (man->unkA2 <= 0) {
            man->unkCC ^= 2;
            func_8012EAC4(man->unk10C, func_80131C40(man, 8), &man->unk288);
            man->unkF0 &= ~2;
            man->unk86 &= ~0x80;
            man->unk86 |= 3;
            func_800EB6D4(man, 3);
            man->unk18 = 2;
        }
        break;
    }
}
