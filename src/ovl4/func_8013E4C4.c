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
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
void func_801301F4(Man *, s32);
void func_8013E6C0(Task *);

s32 func_8013E4C4(Task *arg0) {
    s32 angle;

    SLOT_PTR(Man, arg0->unk2C)->unk8A &= ~0x80;
    if (!(arg0->unk20 & 0x4000)) {
        return 0;
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 0x3C5) {
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & SLOT_PTR(Man, arg0->unk30)->unk82 & 0x3C5) {
#ifdef TARGET_PC
            /* PC: the N64's statement; with the handle macros it needs more than one line. */
            if ((SLOT_PTR(Man, arg0->unk30)->unk80 & 8)
                && func_800EB970(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 120.0f, &angle, 0)) {
#else
            if ((arg0->unk30->unk80 & 8) && func_800EB970(arg0->unk2C, arg0->unk30, 120.0f, &angle, 0)) {
#endif
                func_801301F4(SLOT_PTR(Man, arg0->unk30), 0);
                angle = func_8012E0DC(func_8012E294(SLOT_PTR(Man, arg0->unk2C)->unk10C, angle));
                if (angle < 0x155) {
                    if (SLOT_PTR(Man, arg0->unk2C)->unkEF & 1) {
                        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x28);
                    } else {
                        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x61);
                    }
                    return 1;
                }
            }
            if ((SLOT_PTR(Man, arg0->unk2C)->unk82 & SLOT_PTR(Man, arg0->unk30)->unk82 & 0x3C5)
                && func_800EB970(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 120.0f, &angle, 1)) {
                angle = func_8012E0DC(func_8012E294(angle, SLOT_PTR(Man, arg0->unk2C)->unk10C));
                if (angle < 0x200
#ifdef TARGET_PC
                    /* PC: the N64's statement; with the handle macros it needs more than one line. */
                    && ((SLOT_PTR(Man, arg0->unk30)->unkF6 & 5)
                        || ((SLOT_PTR(Man, arg0->unk30)->unk80 & 0x40)
                            && !(SLOT_PTR(Man, arg0->unk30)->unk80 & 0x200)))) {
#else
                    && ((arg0->unk30->unkF6 & 5) || ((arg0->unk30->unk80 & 0x40) && !(arg0->unk30->unk80 & 0x200)))) {
#endif
                    func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x29);
                    return 1;
                }
            }
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk14 == 0x1B) {
            SLOT_PTR(Man, arg0->unk2C)->unk8A |= 0x80;
        }
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x22);
        return 1;
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 2) {
        func_8013E6C0(arg0);
        return 1;
    }
    if (SLOT_PTR(Man, arg0->unk2C)->unk82 & 0x400) {
        if (SLOT_PTR(Man, arg0->unk30)->unk82 & 1) {
            func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0xCC);
            return 1;
        }
    }
    return 0;
}
