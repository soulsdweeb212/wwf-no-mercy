#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Rec {
    char pad0[0x38];
    s32 unk38;
} Rec;
typedef struct Man {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x1C];
    u16 unk80;
    u16 unk82;
    char pad84[6];
    u16 unk8A;
    char pad8C[0xC];
    u16 unk98;
    char pad9A[0x32];
    s16 unkCC;
    char padCE[0x1B];
    u8 unkE9;
    char padEA[5];
    u8 unkEF;
    char padF0[0x30];
    Vec3 unk120;
    char pad12C[0x1B8];
    SLOT_OF(Rec) unk2E4;
    char pad2E8[0x20];
    s16 unk308;
} Man;
typedef struct Task {
    char pad0[0x14];
    s32 unk14;
    char pad18[8];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern u16 D_8014D228[];
extern u16 D_8014DF6C[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4, func_8012BE50 and func_80131DC8 */
void func_800EB6D4(Man *, s32);
s32 func_8012BE50(Vec3 *, s32);
s32 func_80131DC8(Man *, u16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013A738 */
s32 func_8013A738(Man *, Man *);
#endif
s32 func_8013F820(Man *);
void func_80141880(Man *, s32);

s32 func_8013E280(Task *arg0) {
    s32 move;

    if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 1) {
#ifdef TARGET_PC
        /* PC: the N64's statement; with the handle macros it needs more than one line. */
        if ((SLOT_PTR(Man, arg0->unk2C)->unkCC = func_8012BE50(&SLOT_PTR(Man, arg0->unk2C)->unk120, 1)) != -1
            && (arg0->unk20 & 0xF00) == D_8014D228[SLOT_PTR(Man, arg0->unk2C)->unkCC]
#else
        if ((arg0->unk2C->unkCC = func_8012BE50(&arg0->unk2C->unk120, 1)) != -1 && (arg0->unk20 & 0xF00) == D_8014D228[arg0->unk2C->unkCC]
#endif
            && func_8013F820(SLOT_PTR(Man, arg0->unk2C))) {
            if (arg0->unk22 & 4) {
                move = func_8013A738(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30));
                if (move != 0) {
                    SLOT_PTR(Man, arg0->unk2C)->unk308 = move;
                    func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0xA);
                    return 1;
                }
            }
#ifdef TARGET_PC
            /* PC: the N64's statement; with the handle macros it needs more than one line. */
            if ((SLOT_PTR(Rec, SLOT_PTR(Man, arg0->unk2C)->unk2E4)->unk38 & 0x4000) && (arg0->unk22 & 0x8000)
                && (SLOT_PTR(Man, arg0->unk30)->unk82 & 1) && (SLOT_PTR(Man, arg0->unk30)->unk80 & 8)) {
#else
            if ((arg0->unk2C->unk2E4->unk38 & 0x4000) && (arg0->unk22 & 0x8000) && (arg0->unk30->unk82 & 1) && (arg0->unk30->unk80 & 8)) {
#endif
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x74);
                return 1;
            }
            if (arg0->unk14 != 0 && !(SLOT_PTR(Man, arg0->unk2C)->unkE9 & 1)) {
                func_800EB6D4(SLOT_PTR(void, arg0->unk2C), (SLOT_PTR(Man, arg0->unk2C)->unkEF & 1) ? 0x1B : 0x1C);
                return 1;
            }
        }
    }
    if ((SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) && (arg0->unk22 & 4)) {
        move = func_8013A738(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30));
        if (move != 0 && (arg0->unk20 & (SLOT_PTR(Man, arg0->unk2C)->unk98 & D_8014DF6C[SLOT_PTR(Man, arg0->unk2C)->unk60]))) {
            SLOT_PTR(Man, arg0->unk2C)->unk8A &= 0xFFFB;
            if (func_80131DC8(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unk98) == 1) {
                SLOT_PTR(Man, arg0->unk2C)->unk8A |= 4;
                SLOT_PTR(Man, arg0->unk2C)->unkCC = (SLOT_PTR(Man, arg0->unk2C)->unk60 - 1) & 3;
            } else {
                SLOT_PTR(Man, arg0->unk2C)->unkCC = SLOT_PTR(Man, arg0->unk2C)->unk60;
            }
            if (func_8013F820(SLOT_PTR(Man, arg0->unk2C))) {
                SLOT_PTR(Man, arg0->unk2C)->unk308 = move;
                func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0xA);
                return 1;
            }
        }
    }
    return 0;
}
