#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x80 - 0x18];
    u16 unk80;
    u16 unk82;
    char pad84[0x8A - 0x84];
    u16 unk8A;
    char pad8C[0xEC - 0x8C];
    u8 unkEC;
    char padED[2];
    u8 unkEF;
    char padF0[0xF6 - 0xF0];
    u8 unkF6;
    char padF7[0x10C - 0xF7];
    s32 unk10C;
    char pad110[0x2B8 - 0x110];
    f32 unk2B8;
} Man;
typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    char pad22[0x2C - 0x22];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
s32 func_800EB970(Man *, Man *, f32, s32 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EB77C(Man *, s32, Man *, s32);

s32 func_8013E9C4(Task *arg0) {
    if ((arg0->unk20 & 0x10) && !(SLOT_PTR(Man, arg0->unk2C)->unk82 & 0x400)) {
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) {
            func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 9);
            return 1;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unkEF & 1) {
            func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x8B);
            return 1;
        }
        if (SLOT_PTR(Man, arg0->unk30)->unk80 & 8) {
            if (!(SLOT_PTR(Man, arg0->unk30)->unk80 & 1)) {
                if ((SLOT_PTR(Man, arg0->unk2C)->unk82 & SLOT_PTR(Man, arg0->unk30)->unk82 & 0x3C5)
                    && func_800EB970(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 100.0f, NULL, 0)) {
                    func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x38, SLOT_PTR(Man, arg0->unk30), 0x39);
                    return 1;
                }
            }
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & SLOT_PTR(Man, arg0->unk30)->unk82 & 1) {
#ifdef TARGET_PC
            /* PC: the N64's statement; with the handle macros it needs more than one line. */
            if ((SLOT_PTR(Man, arg0->unk30)->unkEC & 1) && !(SLOT_PTR(Man, arg0->unk30)->unkEC & 2)
                && SLOT_PTR(Man, arg0->unk2C)->unk2B8 < 120.0) {
#else
            if ((arg0->unk30->unkEC & 1) && !(arg0->unk30->unkEC & 2) && arg0->unk2C->unk2B8 < 120.0) {
#endif
                func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x3A, SLOT_PTR(Man, arg0->unk30), 0x3B);
                return 1;
            }
            if ((SLOT_PTR(Man, arg0->unk30)->unkEC & 8) && SLOT_PTR(Man, arg0->unk2C)->unk2B8 < 120.0) {
                func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x40, SLOT_PTR(Man, arg0->unk30), 0x41);
                return 1;
            }
        }
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x4C);
        return 1;
    }
    return 0;
}
