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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
void func_800EC880(Man *, s32);
s32 func_8012069C(Man *, s32, s32);
void func_80121330(Man *, s32, u32);
void func_80122B18(Man *);
s32 func_8012F660(Task *, s32);

void func_80123FDC(Task *task) {
    s32 anim;
    s32 sound;
    s32 hit;

    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        anim = func_80142E24(SLOT_PTR(void, task->unk2C)) * 5 + 0x30CA;
        if (SLOT_PTR(Man, task->unk2C)->unk14 == 0x27) {
            anim++;
            sound = 0x6C;
        } else {
            sound = 0x6B;
        }
        func_8012F848(SLOT_PTR(void, task->unk2C), anim, 3);
        func_800EC880(SLOT_PTR(Man, task->unk2C), sound);
        SLOT_PTR(Man, task->unk2C)->unk18++;
        break;
    case 1:
        hit = func_8012069C(SLOT_PTR(Man, task->unk2C), 0, 3);
        if (hit != -1) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
            func_80121330(SLOT_PTR(Man, task->unk2C), hit, 0x200);
        }
    case 2:
        func_80122B18(SLOT_PTR(Man, task->unk2C));
        func_8012F660(task, 0);
        break;
    }
}
