#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0xC];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x30];
    s32 unk60;
    char pad64[0x14];
    s32 unk78;
    char pad7C[0x6];
    u16 unk82;
    u16 unk84;
    char pad86[0x18];
    s16 unk9E;
    char padA0[0x6];
    s16 unkA6;
    char padA8[0x28];
    s16 unkD0;
    char padD2[0x3A];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x15C];
    Vec3 unk288;
    char pad294[0x4];
    s32 unk298;
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s32 D_8014D1E8[];

void func_800EBB28(Man *, Vec3 *, Vec3 *, s32);
void func_800EBBB4(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 and func_8012E13C */
void func_800EC698(Man *, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130878(Man *, s32);

void func_801336D4(Task *task) {
    Vec3 off;
    Vec3 pos;
    s32 anim;

    if (SLOT_PTR(Man, task->unk2C)->unk14 == 0x86 || SLOT_PTR(Man, task->unk2C)->unk14 == 0x9C) {
        if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x20000) {
            off.x = 0.0f;
            off.y = 0.0f;
            if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x4000000) {
                off.z = -50.0f;
                anim = 0x2E72;
            } else {
                off.z = -77.0f;
                func_800EC698(SLOT_PTR(void, task->unk2C), SLOT_PTR(Man, task->unk2C)->unk9E, 0x9A);
                anim = func_80130878(SLOT_PTR(Man, task->unk2C), 0);
            }
            SLOT_PTR(Man, task->unk2C)->unk2C = D_8014D1E8[SLOT_PTR(Man, task->unk30)->unk60];
            func_8012E374(&SLOT_PTR(Man, task->unk30)->unk120, &off, SLOT_PTR(Man, task->unk2C)->unk2C, &pos);
        } else if (SLOT_PTR(Man, task->unk30)->unk82 & 0x3C0) {
            if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x4000000) {
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 90.0f;
                func_8012E374(&SLOT_PTR(Man, task->unk30)->unk120, &off, SLOT_PTR(Man, task->unk30)->unk10C, &pos);
                SLOT_PTR(Man, task->unk2C)->unk2C = func_8012E13C(SLOT_PTR(Man, task->unk30)->unk10C, 0x800);
                anim = 0x330E;
                SLOT_PTR(Man, task->unk30)->unk84 |= 4;
            } else {
                pos = SLOT_PTR(Man, task->unk2C)->unk120;
                SLOT_PTR(Man, task->unk2C)->unk2C = SLOT_PTR(Man, task->unk2C)->unk24;
                if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x80) {
                    anim = 0x3312;
                } else {
                    anim = 0x3310;
                    SLOT_PTR(Man, task->unk30)->unk84 |= 2;
                }
            }
        } else {
            pos = SLOT_PTR(Man, task->unk30)->unk120;
            switch (SLOT_PTR(Man, task->unk2C)->unk60) {
            case 0:
                pos.z = 345.0f;
                break;
            case 1:
                pos.x = 345.0f;
                break;
            case 2:
                pos.z = -345.0f;
                break;
            case 3:
                pos.x = -345.0f;
                break;
            }
            SLOT_PTR(Man, task->unk2C)->unk2C = D_8014D1E8[SLOT_PTR(Man, task->unk2C)->unk60];
            anim = (SLOT_PTR(Man, task->unk2C)->unk78 & 0x80) ? 0x3272 : 0x3270;
        }
        pos.y = SLOT_PTR(Man, task->unk2C)->unk120.y;
        func_800EBB28(SLOT_PTR(Man, task->unk2C), &SLOT_PTR(Man, task->unk2C)->unk120, &pos, 6);
        func_8012F848(SLOT_PTR(void, task->unk2C), anim, 3);
    } else if (SLOT_PTR(Man, task->unk30)->unk78 & 0x20000) {
        SLOT_PTR(Man, task->unk2C)->unk288.x = 0.0f;
        SLOT_PTR(Man, task->unk2C)->unk288.y = 0.0f;
        SLOT_PTR(Man, task->unk2C)->unk288.z = 0.0f;
        SLOT_PTR(Man, task->unk2C)->unk2C = D_8014D1E8[SLOT_PTR(Man, task->unk2C)->unk60];
        if (SLOT_PTR(Man, task->unk30)->unk78 & 0x4000000) {
            func_8012F848(SLOT_PTR(void, task->unk2C), 0x2E73, 6);
        } else {
            func_800EBBB4(SLOT_PTR(Man, task->unk2C));
            func_8012F848(SLOT_PTR(void, task->unk2C), func_80130878(SLOT_PTR(Man, task->unk30), 1), 2);
        }
    } else {
        if (SLOT_PTR(Man, task->unk2C)->unk82 & 0x3C0) {
            if (SLOT_PTR(Man, task->unk30)->unk78 & 0x4000000) {
                pos = SLOT_PTR(Man, task->unk2C)->unk120;
                SLOT_PTR(Man, task->unk2C)->unk2C = SLOT_PTR(Man, task->unk2C)->unk10C;
            } else {
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 125.0f;
                func_8012E374(&SLOT_PTR(Man, task->unk30)->unk120, &off, SLOT_PTR(Man, task->unk30)->unk2C, &pos);
                pos.y = SLOT_PTR(Man, task->unk2C)->unk120.y;
#ifdef TARGET_PC
                /* PC: the same text on more lines, because the handle macros make it longer. */
                SLOT_PTR(Man, task->unk2C)->unk2C = func_8012E13C(SLOT_PTR(Man, task->unk30)->unk2C,
                                                                  (SLOT_PTR(Man, task->unk2C)->unk84 & 2) ? 0x800 : 0);
#else
                task->unk2C->unk2C = func_8012E13C(task->unk30->unk2C, (task->unk2C->unk84 & 2) ? 0x800 : 0);
#endif
            }
            anim = SLOT_PTR(Man, task->unk30)->unkA6 + 1;
        } else {
            pos = SLOT_PTR(Man, task->unk2C)->unk120;
            switch (SLOT_PTR(Man, task->unk30)->unk60) {
            case 0:
                pos.z = 190.0f;
                break;
            case 1:
                pos.x = 190.0f;
                break;
            case 2:
                pos.z = -190.0f;
                break;
            case 3:
                pos.x = -190.0f;
                break;
            }
            if (SLOT_PTR(Man, task->unk30)->unk78 & 0x80) {
                anim = 0x3273;
                SLOT_PTR(Man, task->unk2C)->unk84 |= 1;
                SLOT_PTR(Man, task->unk2C)->unk2C = D_8014D1E8[SLOT_PTR(Man, task->unk30)->unk60];
            } else {
                anim = 0x3271;
                SLOT_PTR(Man, task->unk2C)->unk2C = func_8012E13C(D_8014D1E8[SLOT_PTR(Man, task->unk30)->unk60], 0x800);
            }
        }
        func_800EBB28(SLOT_PTR(Man, task->unk2C), &SLOT_PTR(Man, task->unk2C)->unk120, &pos, 6);
        func_8012F848(SLOT_PTR(void, task->unk2C), anim, 3);
    }
    SLOT_PTR(Man, task->unk2C)->unk298 = func_8012E294(SLOT_PTR(Man, task->unk2C)->unk2C, SLOT_PTR(Man, task->unk2C)->unk10C) / 6;
    SLOT_PTR(Man, task->unk2C)->unkD0 = 0;
}
