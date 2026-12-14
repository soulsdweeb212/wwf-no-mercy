#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;                         /* 0x24 */
typedef struct Man {
    s32 unk0;
    s32 unk4;
    char pad8[0xC];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    char pad24[0x8];
    s32 unk2C;
    s32 unk30;
    char pad34[0x44];
    s32 unk78;
    char pad7C[0xC];
    u16 unk88;
    u16 unk8A;
    char pad8C[0xC];
    u16 unk98;
    char pad9A[0x2];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    char padA4[0x2];
    s16 unkA6;
    char padA8[0xA];
    s16 unkB2;
    char padB4[0x3C];
    u8 unkF0;
    char padF1[0x21F];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    s32 unk4;
    char pad8[0xC];
    s32 unk14;
    char pad18[0x8];
    u16 unk20;
    u16 unk22;
    char pad24[0x8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
void func_800EB760(Man *);
#endif
void func_800EB77C(Man *, s32, Man *, s32);
void func_800EB948(Man *, s32);
void func_80128014(Man *, Man *);
s32 func_801282BC(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012906C */
void func_8012906C(Man *, Man *, u16);
#endif
u16 func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 */
void func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);

/* state 52: the man who is held */
void func_801278C4(Task *arg0) {
    SLOT_PTR(Man, arg0->unk2C)->unk8A |= 0x2000;
    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        SLOT_PTR(Man, arg0->unk2C)->unkF0 &= 0xF0;
        func_80128014(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30));
        SLOT_PTR(Man, arg0->unk2C)->unkB2 = 0;
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        /* fall through */
    case 1:
        func_8012906C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), arg0->unk22);
        SLOT_PTR(Man, arg0->unk2C)->unkB2++;
        if (func_801282BC(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30))) {
            if (SLOT_PTR(Man, arg0->unk30)->unk78 & 0x200000) {
                SLOT_PTR(Man, arg0->unk2C)->unk18 = 8;
            } else {
                SLOT_PTR(Man, arg0->unk2C)->unk18++;
            }
        }
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->unk30)->unk78 & 0x800) {
            SLOT_PTR(Man, arg0->unk2C)->unk98 = func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0xFFFFE);
        }
        func_8012906C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), arg0->unk22);
        SLOT_PTR(Man, arg0->unk2C)->unkB2++;
        if (SLOT_PTR(Man, arg0->unk30)->unk9C & 1) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 1);
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 7;
        }
        if (SLOT_PTR(Man, arg0->unk30)->unk9C & 8) {
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 9;
        } else if (SLOT_PTR(Man, arg0->unk30)->unk9C & 2) {
            func_800EB948(SLOT_PTR(Man, arg0->unk2C), 4);
        }
        break;
    case 3:
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        /* fall through */
    case 4:
        if (SLOT_PTR(Man, arg0->unk30)->unk14 == 0x51 && !(SLOT_PTR(Man, arg0->unk30)->unk9C & 2)) {
            SLOT_PTR(Man, arg0->unk2C)->unk18 -= 2;
        } else if (SLOT_PTR(Man, arg0->unk30)->unk9C & 4) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk2C), 0), 1);
            func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0x55);
            func_800EB5E0(SLOT_PTR(void, arg0->unk30), 0x56);
            func_800EB760(SLOT_PTR(void, arg0->unk30));
            SLOT_PTR(Man, arg0->unk2C)->unk88 |= 4;
            SLOT_PTR(Man, arg0->unk2C)->unk30 = arg0->unk4;
            SLOT_PTR(Man, arg0->unk30)->unk0 = arg0->unk0;
            SLOT_PTR(Man, arg0->unk2C)->unk78 = SLOT_PTR(Man, arg0->unk30)->unk78;
        } else if ((SLOT_PTR(Man, arg0->unk30)->unk78 & 0x100) && (SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk30)->unk310)->unk20 & 0x100000)) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), (SLOT_PTR(Man, arg0->unk30)->unk78 & 0x80) ? 0x2F46 : 0x2F44, 1);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        } else {
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 6;
        }
        break;
    case 5:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 == 1) {
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 6:
        if (SLOT_PTR(Man, arg0->unk30)->unk78 & 0x180) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 1);
        } else {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 3);
        }
        func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0x56);
        break;
    case 7:
        if (!(SLOT_PTR(Man, arg0->unk30)->unk78 & 0x700)) {
            func_8012C9B0(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 0, 2);
        }
        func_8012F660(arg0, 0);
        break;
    case 8:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012FFF0(SLOT_PTR(void, arg0->unk2C));
            func_8012F848(SLOT_PTR(void, arg0->unk2C), 0x2E85, 1);
            SLOT_PTR(Man, arg0->unk2C)->unkF0 &= 0xF0;
            SLOT_PTR(Man, arg0->unk30)->unkF0 &= 0xF0;
            func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x51, SLOT_PTR(Man, arg0->unk30), 0x52);
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 2;
            SLOT_PTR(Man, arg0->unk30)->unk18 = 2;
            SLOT_PTR(Man, arg0->unk30)->unkB2 = 0;
            SLOT_PTR(Man, arg0->unk30)->unk78 &= 0x804;
            SLOT_PTR(Man, arg0->unk2C)->unk78 = SLOT_PTR(Man, arg0->unk30)->unk78 | 0x80;
            if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 4) {
                SLOT_PTR(Man, arg0->unk2C)->unkB2 = 0xD2;
            } else {
                SLOT_PTR(Man, arg0->unk2C)->unkB2 = 0x96;
            }
        }
        break;
    case 9:
        func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 3);
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        break;
    case 10:
        func_8012C9B0(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 0, 2);
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012FFF0(SLOT_PTR(void, arg0->unk2C));
            SLOT_PTR(Man, arg0->unk2C)->unkB2 = 0;
            SLOT_PTR(Man, arg0->unk2C)->unkF0 &= 0xF0;
            func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 1);
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 2;
        }
        break;
    }
}
