#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x4];
    s32 unk4;
    s32 unk8;
    char padC[0x8];
    s32 unk14;
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[0x4];
    u16 unk80;
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    char padA0[0x30];
    s16 unkD0;
    char padD2[0x1D];
    u8 unkEF;
    char padF0[0xC];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x248];
} Man;                          /* 0x358 */

typedef struct Task {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern Man D_80159990[];

s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(Vec3 *, Vec3 *);
#endif
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

/* two men hold the same opponent: the double-team move starts */
s32 func_801260A4(Task *task) {
    s32 i;
    s32 count;
    s32 partner;
    s32 own;
    Man *a;
    Man *b;

    if ((SLOT_PTR(Man, task->unk30)->unk80 & 0x20) && !(SLOT_PTR(Man, task->unk30)->unkEF & 1)) {
        own = -1;
        count = 0;
        for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
            /* PC: the same text on more lines, because the handle macros make it longer. */
            if (i != SLOT_PTR(Man, task->unk30)->unk9E && D_80159990[i].unk8 == SLOT_PTR(Man, task->unk30)->unk9E &&
                (D_80159990[i].unk82 & SLOT_PTR(Man, task->unk30)->unk82 & 0x3C5) &&
                D_80159990[i].unk14 == 0x50 && D_80159990[i].unk18 == 2 &&
                func_8012E0DC(func_8012E294(SLOT_PTR(Man, task->unk30)->unk10C, D_80159990[i].unk10C)) > 0x600 &&
                func_8012EA74(&SLOT_PTR(Man, task->unk2C)->unkFC, &D_80159990[i].unkFC) < 180.0) {
#else
            if (i != task->unk30->unk9E && D_80159990[i].unk8 == task->unk30->unk9E && (D_80159990[i].unk82 & task->unk30->unk82 & 0x3C5) &&
                D_80159990[i].unk14 == 0x50 && D_80159990[i].unk18 == 2 &&
                func_8012E0DC(func_8012E294(task->unk30->unk10C, D_80159990[i].unk10C)) > 0x600 &&
                func_8012EA74(&task->unk2C->unkFC, &D_80159990[i].unkFC) < 180.0) {
#endif
                count++;
                if (i == SLOT_PTR(Man, task->unk2C)->unk9E) {
                    own = i;
                } else {
                    partner = i;
                }
            }
        }
        if (own != -1) {
            if (count >= 2) {
                if (SLOT_PTR(Man, task->unk2C)->unkD0 >= D_80159990[partner].unkD0) {
                    a = SLOT_PTR(Man, task->unk2C);
                    b = &D_80159990[partner];
                } else {
                    a = &D_80159990[partner];
                    b = SLOT_PTR(Man, task->unk2C);
                }
                a->unk78 |= 0x1008;
                b->unk78 |= 0x1008;
                if (func_8012E294(a->unk10C, b->unk10C) < 0) {
                    a->unk78 |= 0x8000;
                    b->unk78 |= 0x10000;
                } else {
                    a->unk78 |= 0x10000;
                    b->unk78 |= 0x8000;
                }
                a->unk4 = b->unk9E;
                func_800EC698(a, a->unk9E, 0x60);
                func_8012F848(a, func_80130878(a, (a->unk78 & 0x8000) > 0), 3);
                a->unk18 = 4;
                b->unk4 = a->unk9E;
                func_800EC698(b, a->unk9E, 0x60);
                func_8012F848(b, func_80130878(b, (b->unk78 & 0x8000) > 0), 3);
                b->unk18 = 4;
                return 1;
            }
        }
    }
    return 0;
}
