#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Wall {
    char pad0[0x18];
    Vec3 unk18;
    s16 unk24;
    u16 unk26;
    u16 unk28;
    char pad2A[6];
} Wall;                         /* 0x30 */
typedef struct Delta {
    Vec3 d;
    Vec3 len;
    Vec3 ang;
} Delta;
typedef struct Man {
    char pad0[0x60];
    s32 unk60;
    s32 unk64;
    char pad68[0x1A];
    u16 unk82;
    char pad84[0x10];
    u16 unk94;
    char pad96[0x38];
    s16 unkCE;
    char padD0[0x19];
    u8 unkE9;
    char padEA[0x36];
    Vec3 unk120;
    char pad12C[0x21C];
    SLOT_OF(Wall) unk348;
    char pad34C[0xC];
} Man;                          /* 0x358 */

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern Vec3 D_8014D1A8[];
#ifdef TARGET_PC
/* PC: these names are records of the array D_801475A0. A variable of its own would be other memory. */
extern Wall D_801475A0[26];
#define D_801475D0 (D_801475A0[1])
#define D_80147660 (D_801475A0[4])
#define D_801476F0 (D_801475A0[7])
#define D_80147780 (D_801475A0[10])
#else
extern Wall D_801475D0;
extern Wall D_80147660;
extern Wall D_801476F0;
extern Wall D_80147780;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_800EB6D4(Man *, s32);
s32 func_800EBA84(Man *, s32, s32, s32);
s32 func_8011FD20(Task *, s32);
s32 func_8012BE50(Vec3 *, s32);
void func_8012C0A0(Man *, f32);
u16 func_8012C928(Man *, f32, s32, s32);
s32 func_8012E13C(s32, s32);
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
f32 func_8012EB34(Vec3 *, Vec3 *, Delta *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Man *, s32);
#endif
s32 func_80137D90(Man *);
void func_80141880(Man *, s32);

/* state 92: the partner walks to his place on the apron */
void func_8011F8D8(Task *task) {
    Man *man = SLOT_PTR(Man, task->unk2C);
    Wall *wall;
    s32 side;
    s32 angle;
    s32 turn;
    Vec3 pos;
    Delta delta;
    Vec3 v;

    if (func_80137D90(man)) {
        func_800EB6D4(man, 1);
        return;
    }
    man->unkCE = 0;
    if (man->unk82 & 1) {
        if (man->unkE9 & 0x20) {
            side = 0;
            if (man->unk64 == 0 || man->unk64 == 3) {
                turn = -0xAA;
            } else {
                turn = 0xAA;
            }
        } else {
            side = 2;
            if (man->unk64 == 0 || man->unk64 == 3) {
                turn = 0xAA;
            } else {
                turn = -0xAA;
            }
        }
        angle = func_8012EA9C(&man->unk120, &D_8014D1A8[side]);
        turn = func_8012E13C(angle, turn);
        func_8012EAC4(turn, func_80131C40(man, 2), &v);
        func_80131BD0(man, &v);
        func_8012F848(man, func_80130364(task, 0, turn), 3);
        func_800EBA84(man, angle, 0x155, 0);
        func_8012C0A0(man, 2.0f);
        if (func_8012C928(man, 1.0f, 0, 2) && func_8012BE50(&man->unk120, 3) == side) {
            if (((man->unkE9 & 0x20) && (SLOT_PTR(Wall, man->unk348)->unk24 == 1 || SLOT_PTR(Wall, man->unk348)->unk24 == 2)) ||
                (!(man->unkE9 & 0x20) && (SLOT_PTR(Wall, man->unk348)->unk24 == 3 || SLOT_PTR(Wall, man->unk348)->unk24 == 4))) {
                func_800EB6D4(man, 0x6E);
                func_80141880(man, 0);
            }
        }
    } else if (man->unk82 & 2) {
        func_800EB6D4(man, 0x6E);
    } else if (man->unk82 & 0x44) {
        wall = NULL;
        if (man->unkE9 & 0x20) {
            switch (man->unk60) {
            case 0:
                pos.x = 180.0f;
                pos.z = 310.0f;
                wall = &D_801475D0;
                break;
            case 1:
                pos.x = 310.0f;
                pos.z = 180.0f;
                wall = &D_80147660;
                break;
            case 2:
                pos.x = 530.0f;
                pos.z = -310.0f;
                break;
            case 3:
                pos.x = -310.0f;
                pos.z = 530.0f;
                break;
            }
        } else {
            switch (man->unk60) {
            case 0:
                pos.x = -530.0f;
                pos.z = 310.0f;
                break;
            case 1:
                pos.x = 310.0f;
                pos.z = -530.0f;
                break;
            case 2:
                pos.x = -180.0f;
                pos.z = -310.0f;
                wall = &D_801476F0;
                break;
            case 3:
                pos.x = -310.0f;
                pos.z = -180.0f;
                wall = &D_80147780;
                break;
            }
        }
        pos.y = 0.0f;
        func_8012EB34(&man->unk120, &pos, &delta);
        if (!(man->unk94 & 1) && delta.len.y < 10.0) {
            man->unk348 = PTR_SLOT(wall);
            func_800EB6D4(man, 0x6F);
        } else if (func_8011FD20(task, delta.ang.y) && (man->unk82 & 0x40)) {
            func_800EB6D4(man, 0x6E);
        }
    }
}
