#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Anim { char pad0[0x20]; s32 unk20; } Anim;
typedef struct Man {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char pad10[4];
    s32 unk14;
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[8];
    s32 unk30;
    s32 unk34;
    char pad38[0x28];
    s32 unk60;
    s32 unk64;
    char pad68[8];
    s32 unk70;
    s32 unk74;
    s32 unk78;
    char pad7C[4];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[0x12];
    s16 unk9E;
    char padA0[2];
    s16 unkA2;
    s16 unkA4;
    char padA6[4];
    s16 unkAA;
    char padAC[0x20];
    s16 unkCC;
    char padCE[0x15];
    u8 unkE3;
    char padE4[8];
    u8 unkEC;
    char padED[0xA];
    u8 unkF7;
    char padF8[0x14];
    s32 unk10C;
    char pad110[0x1E1];
    u8 unk2F1;
    char pad2F2[0x1E];
    SLOT_OF(Anim) unk310;
    char pad314[0x44];
} Man;                          /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s32 D_8014D1F8[];
extern s32 D_8014D208[];
extern s32 D_8014DB60[];
extern s32 D_80162A7C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010EEE8 */
void func_8010EEE8(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 */
s32 func_800EBA84(Man *, s32, s32, s32);
#endif
s32 func_8012069C(Man *, s32, s32);
void func_80121330(Man *, s32, u32);
s32 func_8012F660(Task *, s32);

void func_80122B6C(Task *task) {
    s32 done;
    s32 hit;

    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_8010EEE8(SLOT_PTR(void, task->unk2C), SLOT_PTR(Man, task->unk2C)->unkCC, 0);
        func_800EC698(SLOT_PTR(void, task->unk2C), SLOT_PTR(Man, task->unk2C)->unk9E, 0xCF);
        func_8012F848(SLOT_PTR(void, task->unk2C), func_80130878(SLOT_PTR(Man, task->unk2C), 0), 2);
        SLOT_PTR(Man, task->unk2C)->unk18++;
        break;
    case 1:
        if (SLOT_PTR(Anim, SLOT_PTR(Man, task->unk2C)->unk310)->unk20 & 0x100000) {
            done = func_800EBA84(SLOT_PTR(void, task->unk2C), D_8014D1F8[SLOT_PTR(Man, task->unk2C)->unkCC], 0x155, 0);
        } else {
            done = func_800EBA84(SLOT_PTR(void, task->unk2C), D_8014D208[SLOT_PTR(Man, task->unk2C)->unkCC], 0x155, 0);
        }
        if (done) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
        }
        break;
    case 2:
        D_80162A7C &= ~D_8014DB60[task->unk0];
        hit = func_8012069C(SLOT_PTR(Man, task->unk2C), 0, 1);
        if (hit != -1) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
            func_80121330(SLOT_PTR(Man, task->unk2C), hit, 0x8000);
        }
    case 3:
#ifdef TARGET_PC
        /* PC: the same text on more lines, because the handle macros make it longer. */
        if ((SLOT_PTR(Anim, SLOT_PTR(Man, task->unk2C)->unk310)->unk20 & 0x4000) &&
            SLOT_PTR(Man, task->unk2C)->unkA4 <= SLOT_PTR(Man, task->unk2C)->unk2F1) {
#else
        if ((task->unk2C->unk310->unk20 & 0x4000) && task->unk2C->unkA4 <= task->unk2C->unk2F1) {
#endif
            SLOT_PTR(Man, task->unk2C)->unk8A |= 0x40;
        }
        func_8012F660(task, 0x400);
        break;
    }
}
