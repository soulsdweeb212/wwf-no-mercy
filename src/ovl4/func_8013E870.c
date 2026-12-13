#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x80 - 0x18];
    u16 unk80;
    u16 unk82;
    char pad84[0x8A - 0x84];
    u16 unk8A;
    char pad8C[0xE9 - 0x8C];
    u8 unkE9;
    u8 unkEA;
    u8 unkEB;
    char padEC[2];
    u8 unkEE;
} Man;
s32 func_800EB970(Man *, Man *, f32, s32 *, s32);
void func_80141880(Man *, s32);
void func_800EB77C(Man *, s32, Man *, s32);

#ifdef TARGET_PC
s32 func_8013E870(void *rec0, void *rec1, u16 buttons) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    Man *arg0 = rec0;
    Man *arg1 = rec1;
#else
s32 func_8013E870(Man *arg0, Man *arg1, u16 buttons) {
#endif
    u16 held = buttons;

    if ((buttons & 0x8000) || ((buttons & 2) && (buttons & 0xF00) && (arg0->unk82 & 0x85))) {
        if ((arg1->unk80 & 8) && !(arg1->unk80 & 1) && (arg0->unk82 & arg1->unk82 & 0x3C5)
            && func_800EB970(arg0, arg1, 100.0f, NULL, 0)) {
            if (arg0->unkE9 & 1) {
                held = buttons & 0x7FFF;
                if (!(buttons & 2)) {
                    return 0;
                }
            }
            arg0->unk8A &= ~8;
            func_80141880(arg0, 0);
            func_800EB77C(arg0, 0x46, arg1, 0x47);
            arg0->unkEB = 0;
            if (held & 0x8000) {
                arg0->unkEB &= ~0x20;
            } else {
                arg0->unkEB |= 0x20;
            }
            if ((held & 0xC000) == 0xC000 && (arg0->unkEE & 4)) {
                arg0->unkEB |= 0x10;
            }
            return 1;
        }
    }
    return 0;
}
