#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x8];
    s32 unk14;
    char pad18[0x50];
    s32 unk68;
    char pad6C[0x16];
    u16 unk82;
    char pad84[0x6];
    u16 unk8A;
    char pad8C[0x2];
    u16 unk8E;
    char pad90[0x14];
    s16 unkA4;
    char padA6[0x49];
    u8 unkEF;
    char padF0[0x1C];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s32 D_8014D238[];
#ifdef TARGET_PC
/* PC: func_80132F28 returns 0 for buttons that name two opposite directions, and the N64 then reads the word before the
 * table at D_8014D238. It is the second half of the object at D_8014D230, which holds 16-bit numbers. */
extern u16 D_8014D230[4];
#define ANGLE_OF(dir) (((dir) != 0) ? D_8014D238[(dir) - 1] : (s32)(((u32)D_8014D230[2] << 16) | D_8014D230[3]))
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE768, func_8012C00C and func_8012C928 */
u16 func_800EE768(Task *, u16);
s32 func_8012C00C(Man *, f32);
s32 func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012ED34 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
s32 func_8012ED34(f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_801302E0(Man *);
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131DC8 and func_80132F28 */
s32 func_80131DC8(Man *, u16);
s32 func_80132F28(u16);
#endif
void func_80144260(Man *);

/* moves a man with the pad */
u16 func_80131E08(Task *task, u16 buttons, u16 flags) {
    Vec3 move;
    f32 fast;
    f32 slow;
    s32 dir;
    s32 angle;
    s32 anim;

    if (SLOT_PTR(Man, task->unk2C)->unk82 & 0x400) {
        return func_800EE768(task, buttons);
    }
    if (buttons & 0xF00) {
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = 0.0f;
        fast = func_80131C40(SLOT_PTR(void, task->unk2C), 2);
        slow = func_80131C40(SLOT_PTR(void, task->unk2C), 3);
        if (SLOT_PTR(Man, task->unk2C)->unk82 & 2) {
            if (buttons & 0x800) {
                move.z = fast;
            }
            if (buttons & 0x100) {
                move.x = fast;
            }
            if (buttons & 0x400) {
                move.z = -fast;
            }
            if (buttons & 0x200) {
                move.x = -fast;
            }
            func_80131BD0(SLOT_PTR(void, task->unk2C), &move);
            dir = func_80131DC8(SLOT_PTR(void, task->unk2C), buttons);
            if (dir != 0) {
                /* the same animation for both directions */
                if (dir == 1) {
                    anim = 0x2E12;
                } else {
                    anim = 0x2E12;
                }
            } else {
                anim = 0x2DE1;
            }
            func_8012F848(SLOT_PTR(void, task->unk2C), anim, 2);
            SLOT_PTR(Man, task->unk2C)->unk68 = func_8012C00C(SLOT_PTR(void, task->unk2C), 4.0f);
        } else {
            if (buttons & 0x800) {
                if (SLOT_PTR(Man, task->unk30)->unk120.z > SLOT_PTR(Man, task->unk2C)->unk120.z) {
                    move.z = fast;
                } else {
                    move.z = slow;
                }
            }
            if (buttons & 0x100) {
                if (SLOT_PTR(Man, task->unk30)->unk120.x > SLOT_PTR(Man, task->unk2C)->unk120.x) {
                    move.x = fast;
                } else {
                    move.x = slow;
                }
            }
            if (buttons & 0x400) {
                if (SLOT_PTR(Man, task->unk30)->unk120.z < SLOT_PTR(Man, task->unk2C)->unk120.z) {
                    move.z = -fast;
                } else {
                    move.z = -slow;
                }
            }
            if (buttons & 0x200) {
                if (SLOT_PTR(Man, task->unk30)->unk120.x < SLOT_PTR(Man, task->unk2C)->unk120.x) {
                    move.x = -fast;
                } else {
                    move.x = -slow;
                }
            }
            dir = func_80132F28(buttons);
            if (!(dir & 1)) {
                move.x *= 0.707106781;
                move.z *= 0.707106781;
            }
            if (flags & 4) {
                move.x *= 0.125;
                move.z *= 0.125;
            }
            if (SLOT_PTR(Man, task->unk2C)->unk8A & 0x20) {
#ifdef TARGET_PC
                /* PC: the same text on more lines, because the handle macros make it longer. */
                if (func_8012E0DC(func_8012E294(SLOT_PTR(Man, task->unk2C)->unk10C, ANGLE_OF(dir))) <= 0x100 &&
                    SLOT_PTR(Man, task->unk30)->unk14 == 0x32) {
#else
                if (func_8012E0DC(func_8012E294(task->unk2C->unk10C, D_8014D238[dir - 1])) <= 0x100 && task->unk30->unk14 == 0x32) {
#endif
                    move.x *= 0.5;
                    move.z *= 0.5;
                    func_80131BD0(SLOT_PTR(void, task->unk2C), &move);
                    func_80131BD0(SLOT_PTR(void, task->unk30), &move);
                } else {
                    SLOT_PTR(Man, task->unk2C)->unk8A &= ~0x20;
                    func_80131BD0(SLOT_PTR(void, task->unk2C), &move);
                    func_8012F848(SLOT_PTR(void, task->unk2C), func_80130364(task, 0, 0), 1);
                }
            } else {
                angle = func_8012ED34(move.x, move.z);
                func_80131BD0(SLOT_PTR(void, task->unk2C), &move);
                if (flags & 2) {
#ifdef TARGET_PC
                    /* PC: the same text on more lines, because the handle macros make it longer. */
                    if ((SLOT_PTR(Man, task->unk2C)->unk68 = func_8012C00C(SLOT_PTR(void, task->unk2C), 4.0f))
                            == SLOT_PTR(Man, task->unk2C)->unk8 &&
                        SLOT_PTR(Man, task->unk30)->unk14 == 0x32 && !(SLOT_PTR(Man, task->unk2C)->unkEF & 1)) {
                        if (func_8012E0DC(func_8012E294(SLOT_PTR(Man, task->unk2C)->unk10C,
                                                        func_8012EA9C(&SLOT_PTR(Man, task->unk2C)->unk120,
                                                                      &SLOT_PTR(Man, task->unk30)->unk120))) <= 0x16
                            && func_8012E0DC(func_8012E294(SLOT_PTR(Man, task->unk2C)->unk10C,
                                                           ANGLE_OF(dir))) <= 0x100) {
#else
                    if ((task->unk2C->unk68 = func_8012C00C(task->unk2C, 4.0f)) == task->unk2C->unk8 && task->unk30->unk14 == 0x32 && !(task->unk2C->unkEF & 1)) {
                        if (func_8012E0DC(func_8012E294(task->unk2C->unk10C, func_8012EA9C(&task->unk2C->unk120, &task->unk30->unk120))) <= 0x16
                            && func_8012E0DC(func_8012E294(task->unk2C->unk10C, D_8014D238[dir - 1])) <= 0x100) {
#endif
                            SLOT_PTR(Man, task->unk2C)->unk8A |= 0x20;
                        }
                    }
                    if (SLOT_PTR(Man, task->unk2C)->unk8A & 0x20) {
                        func_8012F848(SLOT_PTR(void, task->unk2C), 0x2E2D, 3);
                    } else {
                        func_8012F848(SLOT_PTR(void, task->unk2C), func_80130364(task, 0, angle), 3);
                    }
                    if (!(SLOT_PTR(Man, task->unk2C)->unk8E & 1) || SLOT_PTR(Man, task->unk2C)->unkA4 == 1) {
                        func_80144260(SLOT_PTR(Man, task->unk2C));
                        SLOT_PTR(Man, task->unk2C)->unk8E |= 1;
                    }
                }
            }
        }
    } else {
        SLOT_PTR(Man, task->unk2C)->unk8A &= ~0x20;
        if (!(SLOT_PTR(Man, task->unk2C)->unk82 & 1) || !(SLOT_PTR(Man, task->unk30)->unk82 & 0x400)) {
            SLOT_PTR(Man, task->unk2C)->unk68 = func_8012C00C(SLOT_PTR(void, task->unk2C), 4.0f);
        }
        if (flags & 2) {
            if (SLOT_PTR(Man, task->unk2C)->unk82 & 2) {
                func_8012F848(SLOT_PTR(void, task->unk2C), 0x2DE1, 2);
            } else if (func_801302E0(SLOT_PTR(Man, task->unk2C)) == 0) {
                func_8012F848(SLOT_PTR(void, task->unk2C), func_80130364(task, 1, 0), 3);
            }
        }
    }
    return func_8012C928(SLOT_PTR(void, task->unk2C), 1.0f, 0, 2);
}
