#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Wall {
    char pad0[0x18];
    Vec3 unk18;
    s16 unk24;
    u16 unk26;
    u16 unk28;
} Wall;
typedef struct Man {
    char pad0[0x82];
    u16 unk82;
    u16 unk84;
    char pad86[0x63];
    u8 unkE9;
    char padEA[0x22];
    s32 unk10C;
    char pad110[0x238];
    SLOT_OF(Wall) unk348;
    char pad34C[0xC];
} Man;                          /* 0x358 */

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_8014D238[];
extern u8 D_8016B928;

void func_800EB77C(Man *, s32, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011B168 */
s32 func_8011B168();           /* called without its Task: it is still in a0 */
#endif
u16 func_8012D58C(Man *, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
#endif
Vec3 *func_8012EE4C(Vec3 *, f32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(Vec3 *, Vec3 *);
#endif

/* whip against the wall in front: starts the state pair for that wall; 1 = started, 2 = over the ropes */
s32 func_8011C5AC(Task *task) {
    Vec3 v;
    Vec3 front;
    s32 id;

    if (D_80097EC0 & 0x10000) {
        return 0;
    }
#ifdef TARGET_PC
    /* PC: the N64 call passes no argument: task is still in a0, where the callee reads it. The PC passes it. */
    func_8012EAC4(D_8014D238[func_8011B168(task)], 100.0f, &v.x);
#else
    func_8012EAC4(D_8014D238[func_8011B168()], 100.0f, &v);
#endif
    if (func_8012D58C(SLOT_PTR(Man, task->unk2C), &v)) {
#ifdef TARGET_PC
        /* PC: port_decls.h declares the last parameter f32 *. */
        func_8012EAC4(SLOT_PTR(Man, task->unk2C)->unk10C, 1.0f, &front.x);
#else
        func_8012EAC4(task->unk2C->unk10C, 1.0f, &front);
#endif
        if (func_8012EF14(&front, &SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk18) > -0.707106781) {
            if (SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk28 & 0x80) {
                id = SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk24;
                if (id >= 1 && id <= 4 &&
                    (!(SLOT_PTR(Man, task->unk2C)->unk82 & 1) || !(D_800A9950 & 0x400))) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xD, SLOT_PTR(Man, task->unk30), 0xE);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 1;
                    return 1;
                }
                if (id >= 0x1D && id <= 0x36) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xF, SLOT_PTR(Man, task->unk30), 0x10);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 2;
                    return 1;
                }
                if (id >= 0x19 && id <= 0x1B) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xF, SLOT_PTR(Man, task->unk30), 0x10);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 4;
                    return 1;
                }
                if (SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk26 & 0x20) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xD, SLOT_PTR(Man, task->unk30), 0xE);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 0x10;
                    return 1;
                }
                if (id == 0xA6) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xF, SLOT_PTR(Man, task->unk30), 0x10);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 8;
                    return 1;
                }
                if (SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk26 & 0x40) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xD, SLOT_PTR(Man, task->unk30), 0xE);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 0x20;
                    return 1;
                }
                if (id >= 0x9C && id <= 0x9F) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xF, SLOT_PTR(Man, task->unk30), 0x10);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 0x40;
                    return 1;
                }
                if (SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk26 & 0x80) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xD, SLOT_PTR(Man, task->unk30), 0xE);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 0x80;
                    return 1;
                }
                if (id >= 0xC4 && id <= 0xC7) {
                    if ((id == 0xC5 && !(D_8016B928 & 0x20)) ||
                        (id == 0xC7 && !(D_8016B928 & 0x40)) ||
                        id == 0xC4 || id == 0xC6) {
                        func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xF, SLOT_PTR(Man, task->unk30), 0x10);
                        SLOT_PTR(Man, task->unk2C)->unk84 |= 0x100;
                        return 1;
                    }
                }
                if (SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk26 & 0x1000) {
                    func_800EB77C(SLOT_PTR(Man, task->unk2C), 0xD, SLOT_PTR(Man, task->unk30), 0xE);
                    SLOT_PTR(Man, task->unk2C)->unk84 |= 0x200;
                    return 1;
                }
            }
            func_8012EE4C(&v, 2.0f, &v);
            if (func_8012D58C(SLOT_PTR(Man, task->unk30), &v)) {
                if (SLOT_PTR(Wall, SLOT_PTR(Man, task->unk30)->unk348)->unk28 & 0x200) {
                    SLOT_PTR(Man, task->unk2C)->unk348 = SLOT_PTR(Man, task->unk30)->unk348;
                }
            }
            if (SLOT_PTR(Wall, SLOT_PTR(Man, task->unk2C)->unk348)->unk28 & 0x200) {
                if (SLOT_PTR(Man, task->unk30)->unkE9 & 0x10) {
                    if (!(D_80097EC0 & 0x100000) && !(D_800A9950 & 0x200000)) {
                        return 2;
                    }
                }
            }
        }
    }
    return 0;
}
