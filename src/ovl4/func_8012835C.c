#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x14];
    s32 unk78;
    char pad7C[0x8];
    u16 unk84;
    char pad86[0x12];
    u16 unk98;
    char pad9A[0x36];
    s16 unkD0;
    char padD2[0x2A];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x248];
} Man;                          /* 0x358 */

typedef struct Task {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

typedef struct Place {
    Vec3 offset;
    s32 unkC;
    s32 angle;
    s32 unk14;
} Place;                        /* 0x18 */

extern u16 D_801469C0[];
extern u16 D_801469C8[];
extern s32 D_8014D238[];

u16 func_8012C974(Man *, Man *, s32, f32, s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Place *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 and func_80132F28 */
void func_80131BD0(Man *, Vec3 *);
s32 func_80132F28(u16);
#endif

/* the man who holds the other moves with the stick */
void func_8012835C(Task *task, Place *place) {
    s32 dir;
    s32 diff;
    s32 side;
    f32 speed;
    Vec3 pos;
    Vec3 move;

    if (!(SLOT_PTR(Man, task->unk2C)->unk84 & 2)) {
        if (task->unk20 & 0xF00) {
            if (++SLOT_PTR(Man, task->unk2C)->unkD0 >= 7) {
                SLOT_PTR(Man, task->unk2C)->unk84 |= 2;
            }
        } else {
            SLOT_PTR(Man, task->unk2C)->unkD0 = 0;
        }
        if (!(SLOT_PTR(Man, task->unk2C)->unk84 & 2)) {
            return;
        }
    }
    if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x800) {
        dir = func_80132F28(task->unk20);
        if (dir != 0) {
            diff = func_8012E294(SLOT_PTR(Man, task->unk2C)->unk10C, D_8014D238[dir - 1]);
            if (func_8012E0DC(diff) >= 0xE4 && func_8012E0DC(diff) < 0x71D) {
                if (diff < 0) {
                    diff = -0x2D;
                } else {
                    diff = 0x2D;
                }
                SLOT_PTR(Man, task->unk2C)->unk10C = func_8012E13C(SLOT_PTR(Man, task->unk2C)->unk10C, diff);
                SLOT_PTR(Man, task->unk30)->unk10C = func_8012E13C(SLOT_PTR(Man, task->unk30)->unk10C, diff);
                place->angle = func_8012E13C(place->angle, diff);
                speed = 0.0f;
            } else if (func_8012E0DC(diff) < 0x400) {
                speed = 2.0f;
            } else {
                speed = -2.0f;
            }
        } else {
            speed = 0.0f;
        }
        func_8012E374(&SLOT_PTR(Man, task->unk30)->unkFC, place, place->angle, &pos);
        pos.y = SLOT_PTR(Man, task->unk2C)->unkFC.y;
        func_8012ECA0(&SLOT_PTR(Man, task->unk2C)->unkFC, &pos, &move);
        func_80131BD0(SLOT_PTR(void, task->unk2C), &move);
#ifdef TARGET_PC
        /* PC: port_decls.h declares the last parameter f32 *. */
        func_8012EAC4(SLOT_PTR(Man, task->unk2C)->unk10C, speed, &move.x);
#else
        func_8012EAC4(task->unk2C->unk10C, speed, &move);
#endif
        func_80131BD0(SLOT_PTR(void, task->unk2C), &move);
        func_80131BD0(SLOT_PTR(void, task->unk30), &move);
        SLOT_PTR(Man, task->unk2C)->unk98 = func_8012C974(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0, 4.0f, 0xFFFFE);
    } else if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x600) {
        if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x200) {
            side = SLOT_PTR(Man, task->unk30)->unk60;
        } else {
            side = SLOT_PTR(Man, task->unk2C)->unk60;
        }
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = 0.0f;
        if (task->unk20 & D_801469C0[side]) {
            switch (side) {
            case 0:
                move.x = 2.0f;
                break;
            case 1:
                move.z = -2.0f;
                break;
            case 2:
                move.x = -2.0f;
                break;
            case 3:
                move.z = 2.0f;
                break;
            }
        }
        if (task->unk20 & D_801469C8[side]) {
            switch (side) {
            case 0:
                move.x = -2.0f;
                break;
            case 1:
                move.z = 2.0f;
                break;
            case 2:
                move.x = 2.0f;
                break;
            case 3:
                move.z = -2.0f;
                break;
            }
        }
        func_80131BD0(SLOT_PTR(void, task->unk2C), &move);
        func_80131BD0(SLOT_PTR(void, task->unk30), &move);
        if (SLOT_PTR(Man, task->unk2C)->unk78 & 0x200) {
            func_8012C974(SLOT_PTR(Man, task->unk30), SLOT_PTR(Man, task->unk2C), 0, 4.0f, 0xFFFFE);
        } else {
            func_8012C974(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0, 4.0f, 0xFFFFE);
        }
    }
}
