#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Move { char pad0[4]; s16 unk4; char pad6[0x1A]; s32 unk20; } Move;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x8];
    s32 unk24;
    char pad28[0x58];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
    char pad88[0x4];
    u16 unk8C;
    char pad8E[0x10];
    s16 unk9E;
    s16 unkA0;
    char padA2[0x47];
    u8 unkE9;
    char padEA[0x2];
    u8 unkEC;
    char padED[0x1F];
    s32 unk10C;
    char pad110[0x1A8];
    f32 unk2B8;
    char pad2BC[0x4C];
    s16 unk308;
    char pad30A[0x6];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                          /* 0x358 */

typedef struct Task {
    s32 unk0;
    char pad4[0x20];
    u16 unk24;
    char pad26[6];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern Man D_80159990[];
extern s32 D_8014DB60[];
extern s32 D_80162A7C;

void func_800EB948(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
s32 func_8012069C(Man *, s32, s32);
void func_80121330(Man *, s32, u32);
void func_80122B18(Man *);
void func_8012C0D8(Man *);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130878(Man *, s32);

/* state 07 */
void func_80122D24(Task *task) {
    s32 move;
    s32 hit;
    s32 flags;
    s32 i;

    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        if (SLOT_PTR(Man, task->unk2C)->unk82 & SLOT_PTR(Man, task->unk30)->unk82 & 1) {
#ifdef TARGET_PC
            /* PC: the same text on more lines, because the handle macros make it longer. */
            if (((SLOT_PTR(Man, task->unk30)->unk80 & 0x20) && (SLOT_PTR(Man, task->unk30)->unk86 & 0x20) &&
                 (SLOT_PTR(Man, task->unk30)->unk86 & 8)) || SLOT_PTR(Man, task->unk30)->unk14 == 0x18) {
#else
            if (((task->unk30->unk80 & 0x20) && (task->unk30->unk86 & 0x20) && (task->unk30->unk86 & 8)) || task->unk30->unk14 == 0x18) {
#endif
                move = 0xC8;
            } else if (SLOT_PTR(Man, task->unk30)->unkEC & 8) {
                move = 0xCC;
            } else {
                move = (SLOT_PTR(Man, task->unk2C)->unk86 & 4) ? 0xC0 : 0xC4;
            }
        } else {
            move = (SLOT_PTR(Man, task->unk2C)->unk86 & 4) ? 0xC0 : 0xC4;
        }
        if (move != 0xCC && (task->unk24 & 0x8000)) {
            move += 2;
        }
        func_800EC698(SLOT_PTR(void, task->unk2C), task->unk0, move);
        func_800EB948(SLOT_PTR(Man, task->unk2C), 2);
        break;
    case 1:
        func_800EC698(SLOT_PTR(void, task->unk2C), task->unk0, SLOT_PTR(Move, SLOT_PTR(Man, task->unk2C)->unk310)->unk4);
        SLOT_PTR(Man, task->unk2C)->unk10C = SLOT_PTR(Man, task->unk2C)->unk24;
        SLOT_PTR(Man, task->unk2C)->unk18++;
        /* fallthrough */
    case 2:
        func_8012F848(SLOT_PTR(void, task->unk2C), func_80130878(SLOT_PTR(Man, task->unk2C), 0), 1);
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unk8C & 0x10)) {
                break;
            }
        }
#ifdef TARGET_PC
        /* PC: the same text on more lines, because the handle macros make it longer. */
        if (i == 4 && (((SLOT_PTR(Man, task->unk2C)->unk82 & 1) && (SLOT_PTR(Man, task->unk30)->unk82 & 3)) ||
                       ((SLOT_PTR(Man, task->unk2C)->unk82 & 4) && (SLOT_PTR(Man, task->unk30)->unk82 & 4))) &&
            (SLOT_PTR(Man, task->unk2C)->unkE9 & SLOT_PTR(Man, task->unk30)->unkE9 & 0x10) &&
            !(SLOT_PTR(Man, task->unk30)->unk80 & 8) && SLOT_PTR(Man, task->unk2C)->unk2B8 <= 200.0 &&
            func_8012E0DC(func_8012E294(SLOT_PTR(Man, task->unk2C)->unk10C,
                                        SLOT_PTR(Man, task->unk2C)->unk24)) < 0x72) {
#else
        if (i == 4 && (((task->unk2C->unk82 & 1) && (task->unk30->unk82 & 3)) || ((task->unk2C->unk82 & 4) && (task->unk30->unk82 & 4))) &&
            (task->unk2C->unkE9 & task->unk30->unkE9 & 0x10) && !(task->unk30->unk80 & 8) && task->unk2C->unk2B8 <= 200.0 &&
            func_8012E0DC(func_8012E294(task->unk2C->unk10C, task->unk2C->unk24)) < 0x72) {
#endif
            SLOT_PTR(Man, task->unk2C)->unk8C |= 0x10;
        }
        SLOT_PTR(Man, task->unk2C)->unk18++;
        /* fallthrough */
    case 3:
        D_80162A7C &= ~D_8014DB60[task->unk0];
        hit = func_8012069C(SLOT_PTR(Man, task->unk2C), 0, 1);
        if (hit != -1) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
            switch (SLOT_PTR(Man, task->unk2C)->unk308) {
            case 0xC8:
            case 0xCA:
                flags = 0x10;
                break;
            case 0xCC:
                flags = 0x4000;
                break;
            default:
                flags = 8;
                break;
            }
            func_80121330(SLOT_PTR(Man, task->unk2C), hit, flags);
        }
        /* fallthrough */
    case 4:
        func_8012C0D8(SLOT_PTR(Man, task->unk2C));
        func_80122B18(SLOT_PTR(Man, task->unk2C));
        func_8012F660(task, 0);
        break;
    }
}
