#include "common.h"

typedef struct {
    u8 pad0[0x78];
    s32 unk78;
    u8 pad7C[4];
    u16 unk80;
    u16 unk82;
    u8 pad84[8];
    u16 unk8C;
    u8 pad8E[0xA2 - 0x8E];
    s16 unkA2;
    s16 unkA4;
    u8 padA6[0xB4 - 0xA6];
    s16 unkB4;
    u8 padB6[0xCC - 0xB6];
    u16 unkCC;
    u8 padCE[0xE4 - 0xCE];
    u8 unkE4;
    u8 padE5[0xF0 - 0xE5];
    u8 unkF0;
    u8 padF1[0x2EE - 0xF1];
    u8 unk2EE;
    u8 pad2EF[0x2FD - 0x2EF];
    u8 unk2FD;
} Man;

typedef struct {
    u8 pad0[0x2C];
    SLOT_OF(Man) man;
    SLOT_OF(Man) other;
} Task;

void func_800EB77C(Man *, s32, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(Man *, Man *, s32);
#endif
void func_800ED6E8(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
void func_800EE1E4(Man *);
#endif
s32 func_8011241C(Man *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_801227A4(Man *, Man *, Man *, s32);
void func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
void func_8012CA7C(Man *, Man *, s32, s32);
void func_8012F848(Man *, s32, s32);
void func_8012FFF0(Man *);
s32 func_80130878(Man *, s32);
#endif

void func_800E9174(Task *arg0) {
    s32 flags;
    u16 saved;

    if (!(SLOT_PTR(Man, arg0->other)->unk78 & 0x100)) {
        if (SLOT_PTR(Man, arg0->other)->unk78 & 0x600) {
            if (SLOT_PTR(Man, arg0->man)->unk2EE == 1) {
                SLOT_PTR(Man, arg0->man)->unk82 &= 0xF800;
                SLOT_PTR(Man, arg0->man)->unk82 |= 1;
            }
            if (SLOT_PTR(Man, arg0->man)->unk2EE == 3) {
                SLOT_PTR(Man, arg0->man)->unk82 &= 0xF800;
                SLOT_PTR(Man, arg0->man)->unk82 |= 2;
            }
            if (SLOT_PTR(Man, arg0->man)->unk2EE == 2) {
                SLOT_PTR(Man, arg0->man)->unk82 &= 0xF800;
                SLOT_PTR(Man, arg0->man)->unk82 |= 4;
            }
            flags = 0x300;
            if (SLOT_PTR(Man, arg0->other)->unkCC & 1) {
                flags = 0xC00;
            }
            if (SLOT_PTR(Man, arg0->man)->unkA4 < SLOT_PTR(Man, arg0->man)->unk2FD) {
                saved = SLOT_PTR(Man, arg0->man)->unk80;
                SLOT_PTR(Man, arg0->man)->unk82 &= 0xF800;
                SLOT_PTR(Man, arg0->man)->unk82 |= 1;
                func_8012C9B0(SLOT_PTR(void, arg0->man), SLOT_PTR(void, arg0->other), 0, 4.0f, flags, 0xFFFFE);
                SLOT_PTR(Man, arg0->man)->unk80 = saved;
            } else {
                func_8012C9B0(SLOT_PTR(void, arg0->man), SLOT_PTR(void, arg0->other), 0, 6.0f, flags, 0xFFFFE);
            }
        } else {
            func_8012CA7C(SLOT_PTR(Man, arg0->man), SLOT_PTR(Man, arg0->other), 0, 0);
        }
    }
    if (SLOT_PTR(Man, arg0->other)->unkF0 & 1) {
        func_8012F848(SLOT_PTR(Man, arg0->man), func_80130878(SLOT_PTR(void, arg0->man), 0), 1);
        SLOT_PTR(Man, arg0->man)->unk78 = SLOT_PTR(Man, arg0->other)->unk78;
        func_800EC990(SLOT_PTR(Man, arg0->man), SLOT_PTR(Man, arg0->other), 1);
        func_800EB77C(SLOT_PTR(Man, arg0->man), 0x55, SLOT_PTR(Man, arg0->other), 0x56);
        return;
    }
    func_800EE1E4(SLOT_PTR(void, arg0->man));
    if (SLOT_PTR(Man, arg0->man)->unkA2 <= 0) {
        SLOT_PTR(Man, arg0->man)->unkB4 = func_8011241C(SLOT_PTR(Man, arg0->man), 0, 2);
        SLOT_PTR(Man, arg0->man)->unkE4 = 0;
        func_8012FFF0(SLOT_PTR(Man, arg0->man));
        func_800ED6E8(SLOT_PTR(Man, arg0->man));
        if (!(SLOT_PTR(Man, arg0->man)->unk8C & 0x400)) {
            func_801227A4(SLOT_PTR(Man, arg0->other), SLOT_PTR(Man, arg0->other), SLOT_PTR(Man, arg0->man), 2);
        }
        SLOT_PTR(Man, arg0->man)->unk8C &= ~0x400;
    }
}
