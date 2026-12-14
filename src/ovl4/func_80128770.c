#include "common.h"

typedef struct Man {
    char pad0[0x78];
    s32 unk78;
    char pad7C[0x36];
    s16 unkB2;
} Man;
typedef struct Task {
    char pad0[0x14];
    s32 unk14;
    char pad18[0xA];
    u16 unk22;
    char pad24[2];
    u16 unk26;
    char pad28[4];
    SLOT_OF(Man) unk2C;
} Task;
s32 func_800ED9C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

s32 func_80128770(Task *arg0) {
    s32 anim;

    if (func_800ED9C4()) {
        SLOT_PTR(Man, arg0->unk2C)->unkB2 = 0;
    }
    if ((arg0->unk26 & 0xC030) == 0x10) {
        SLOT_PTR(Man, arg0->unk2C)->unkB2 = 0;
    }
    if (--SLOT_PTR(Man, arg0->unk2C)->unkB2 < 0) {
        if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x800) {
            anim = (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x80) ? 0x2E87 : 0x2E83;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100) {
            anim = (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x80) ? 0x2E8F : 0x2E8B;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x200) {
            anim = 0x2E93;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x400) {
            anim = 0x2E97;
        }
        func_8012F848(SLOT_PTR(void, arg0->unk2C), anim, 1);
        return 2;
    }
    if (arg0->unk14 != 0 && (SLOT_PTR(Man, arg0->unk2C)->unk78 & 1)) {
        SLOT_PTR(Man, arg0->unk2C)->unk78 |= 0x400000;
        return 1;
    }
    return (arg0->unk22 & 0xC02D) != 0;
}
