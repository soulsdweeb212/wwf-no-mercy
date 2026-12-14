#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x8];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x50];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    char padA4[0x20];
    SLOT_OF(s16) unkC4;
    char padC8[0x34];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x138];
    Vec3 unk264;
} Man;

typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s16 D_8014DC50[4][5];
extern s16 D_8014DC78[4][3];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
s32 func_800EBA84(Man *, s32, s32, s32);
void func_800EB6D4(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
void func_800EB760(Man *);
#endif
s32 func_800ED6E8(Man *);
void func_8012CA34(Man *, Man *, f32, Vec3 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C and func_8012E13C */
void func_8012CA7C(Man *, Man *, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130364(Task *, s32, s32);
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132374 */
s32 func_80132374(Task *, Vec3 *, s32);
#endif

#ifdef TARGET_PC
/* PC: unkC4 holds a handle, which cannot be stepped. This moves the address behind it by n entries, stores the new
 * one's handle and gives the old address. */
static s16 *step_unkC4(Man *man, s32 n) {
    s16 *p = SLOT_PTR(s16, man->unkC4);
    man->unkC4 = PTR_SLOT(p + n);
    return p;
}

#endif
void func_80133CC0(Task *task) {
    Man *man;
    Man *other;
    Vec3 off;
    Vec3 pos;
    s32 angle;
    s32 n;
    s32 done;

    man = SLOT_PTR(Man, task->unk2C);
    other = SLOT_PTR(Man, task->unk30);
    switch (man->unk18) {
    case 0:
        man->unk80 |= 1;
        man->unk8A |= 0x100;
        func_8012F848(man, func_80130364(task, 0, 0), 3);
        man->unk18++;
        break;
    case 1:
        if (func_8012E294(other->unk10C, man->unk24) < 0) {
            off.x = -80.0f;
            angle = 0x400;
            n = 0;
        } else {
            off.x = 80.0f;
            angle = -0x400;
            n = 1;
        }
        off.y = 0.0f;
        if (other->unk8A & 1) {
            n += 2;
            if (!(other->unk80 & 0x10)) {
                off.z = -9.0f;
            } else {
                off.z = 9.0f;
            }
        } else {
            if (other->unk80 & 0x10) {
                off.z = 0.0f;
            } else {
                off.z = 9.0f;
            }
        }
        func_8012E374(&other->unk120, &off, other->unk10C, &pos);
        pos.y = man->unkFC.y;
        func_80132374(task, &pos, 0);
        man->unk2C = func_8012E13C(other->unk10C, angle);
        if (other->unk80 & 0x10) {
            man->unkC4 = PTR_SLOT(D_8014DC78[n]);
        } else {
            man->unkC4 = PTR_SLOT(D_8014DC50[n]);
        }
        man->unk18++;
    case 2:
        man->unk80 |= 1;
        man->unk8A |= 0x100;
        func_8012CA34(man, other, 2.0f, &SLOT_PTR(Man, task->unk2C)->unk264, 2);
        done = func_80132374(task, NULL, 1);
        done += func_800EBA84(man, man->unk2C, 0x38, 0);
        if (done == 2) {
            if (other->unk80 & 0x10) {
                man->unk9C |= 8;
                man->unk18 = 4;
            } else {
                man->unk18++;
            }
#ifdef TARGET_PC
            func_8012F848(man, *step_unkC4(man, 1), 2);
#else
            func_8012F848(man, *man->unkC4++, 2);
#endif
            man->unk9C |= 1;
        }
        break;
    case 3:
        func_8012CA7C(man, other, 0, 0);
        if (man->unkA2 <= 0) {
            if (task->unk20 & 0x10) {
                man->unk18++;
            } else {
#ifdef TARGET_PC
                step_unkC4(man, 3);
#else
                man->unkC4 += 3;
#endif
                man->unk9C |= 4;
                man->unk18 = 7;
            }
#ifdef TARGET_PC
            func_8012F848(man, *step_unkC4(man, 1), 0);
#else
            func_8012F848(man, *man->unkC4++, 0);
#endif
        }
        break;
    case 4:
        func_8012CA7C(man, other, 0, 0);
        if (man->unkA2 <= 0) {
            if (man->unk9C & 2) {
                if (other->unk8A & 1) {
                    man->unk9C |= 0x10;
                }
#ifdef TARGET_PC
                step_unkC4(man, 1);
#else
                man->unkC4++;
#endif
            }
#ifdef TARGET_PC
            func_8012F848(man, *step_unkC4(man, 1), 0);
#else
            func_8012F848(man, *man->unkC4++, 0);
#endif
            man->unk18++;
        }
        break;
    case 5:
        func_8012CA7C(man, other, 0, 0);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (man->unk9C & 0x10) {
                func_8012F848(man, 0x2E85, 1);
                man->unk18++;
            } else {
                if (man->unk9C & 2) {
                    func_800ED6E8(man);
                } else {
                    func_800EB6D4(man, 0x30);
                }
                func_800EB760(man);
            }
        }
        break;
    case 6:
        func_8012F848(man, func_80130878(other, 1), 1);
        break;
    case 7:
        func_8012CA7C(man, other, 0, 0);
        func_8012F660(task, 0);
        break;
    }
}
