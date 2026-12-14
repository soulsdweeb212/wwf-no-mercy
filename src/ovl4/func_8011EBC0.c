#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Looks {
    char pad0[0x34];
    s32 unk34;
} Looks;
typedef struct Wall {
    char pad0[0x18];
    Vec3 unk18;
    s16 unk24;
    u16 unk26;
    u16 unk28;
} Wall;
typedef struct Seg {
    Wall *first;
    Wall *last;
} Seg;
typedef struct Man {
    char pad0[0x4];
    s32 unk4;
    char pad8[0xC];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x4];
    s32 unk34;
    char pad38[0x4];
    s32 unk3C;
    char pad40[0x20];
    s32 unk60;
    char pad64[0x1C];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[0x4];
    u16 unk8A;
    char pad8C[0xE];
    u16 unk9A;
    char pad9C[0x6];
    s16 unkA2;
    char padA4[0x2];
    s16 unkA6;
    char padA8[0x47];
    u8 unkEF;
    char padF0[0xC];
    Vec3 unkFC;
    char pad108[0x1DC];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x60];
    SLOT_OF(Wall) unk348;
    char pad34C[0x4];
#ifdef TARGET_PC
    u32 unk350; /* PC: the handle of a Seg ** */
#else
    Seg **unk350;
#endif
    char pad354[0x4];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    s32 unk4;
    char pad8[0x18];
    u16 unk20;
    char pad22[0x2];
    u16 unk24;
    char pad26[0x6];
    SLOT_OF(Man) unk2C;
    char pad30[0x4];
    SLOT_OF(Man) unk34;
    char pad38[0x4];
    SLOT_OF(Man) unk3C;
} Task;
typedef struct Item {
    s32 unk0;
    s32 unk4;
    char pad8[0xAC];
} Item;                         /* 0xB4 */

extern u8 D_8016B928;
extern Item D_8016AE10[];
extern u16 D_80146790[2][3];
/* NULL-ended wall lists */
extern Seg *D_80146C28[];
extern Seg *D_80146C30[];
extern Seg *D_801470E8[];
extern Seg *D_801470F0[];
extern Seg *D_80147E28[];
extern Seg *D_80147E30[];
extern Seg *D_8014B784[];
extern Seg *D_8014B804[];
extern Seg *D_8014BD0C[];
extern Seg *D_8014C658[];
extern Seg *D_8014C6D8[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
void func_800EB948(Man *, s32);
s32 func_8011CD3C(Man *);
s32 func_801203D0(Man *);
void func_8012C070(Man *, s32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012ED58 */
u16 func_8012C928(Man *, f32, s32, s32);
s32 func_8012ED58(Vec3 *);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);
void func_80141880(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(Man *);
#endif

/* state 6F: back through the ropes */
void func_8011EBC0(Task *task) {
    Man *man = SLOT_PTR(Man, task->unk2C);
    s32 n;
    s32 i;
    s32 side;

    switch (man->unk18) {
    case 0:
        if (man->unk82 & 2) {
            man->unk82 = 1;
            if (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x10000) {
                n = 0x2F5C;
            } else if (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x80000) {
                n = 0x2F5F;
            } else if ((SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x78000) && func_8011CD3C(man) >= 0x80) {
                if (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x8000) {
                    n = 0x2F5B;
                }
                if (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x20000) {
                    n = 0x2F5D;
                }
                if (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x40000) {
                    n = 0x2F5E;
                }
            } else {
                n = 0x2F5A;
            }
            func_8012F848(man, n, 2);
            man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
            if (man->unk9A & 0x300) {
                man->unk350 = PTR_SLOT(D_801470E8);
            }
            if (man->unk9A & 0xC00) {
                man->unk350 = PTR_SLOT(D_801470F0);
            }
            man->unk18 = 3;
            break;
        }
        if (man->unk82 & 0x400) {
            man->unk82 = 1;
            man->unk84 |= 0x40;
            func_8012F848(man, 0x3205, 0xE);
            if (man->unk60 & 1) {
                man->unk9A = 0xC00;
                man->unk350 = PTR_SLOT(D_80146C30);
            } else {
                man->unk9A = 0x300;
                man->unk350 = PTR_SLOT(D_80146C28);
            }
            man->unk18 = 3;
            break;
        }
        if (man->unk84 & 0x33) {
            if ((man->unkEF & 1) && D_8016AE10[man->unk3C].unk4 == 0x19) {
                func_80141880(man, 0);
            }
        } else {
            man->unk82 = 2;
            if ((man->unk84 & 0xC) || !func_801203D0(man)) {
                func_80141880(man, 0);
            }
        }
        func_8012F848(man, func_80130364(task, 1, 0), 0);
        func_80134420(man, NULL, 0);
        man->unk18++;
        /* fall through */
    case 1:
        man->unk80 |= 1;
        if (func_801356A4(man, 0)) {
            if (man->unk84 & 1) {
                if (D_8016B928 & 4) {
                    man->unk82 = 0x40;
                    func_8012F848(SLOT_PTR(Man, task->unk2C), 0x32D8, 2);
                    man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                    if (man->unk9A & 0x300) {
                        man->unk350 = PTR_SLOT(D_80147E28);
                    }
                    if (man->unk9A & 0xC00) {
                        man->unk350 = PTR_SLOT(D_80147E30);
                    }
                    man->unk18 = 3;
                } else {
                    man->unk82 = 4;
                    func_800EB5E0(man, 1);
                }
            } else if (man->unk84 & 2) {
                man->unk82 = 0x80;
                func_8012F848(SLOT_PTR(Man, task->unk2C), 0x32D8, 2);
                man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                man->unk350 = PTR_SLOT(D_8014BD0C);
                man->unk18 = 3;
            } else if (man->unk84 & 0x10) {
                if (D_8016B928 & 8) {
                    man->unk82 = 0x100;
                    func_8012F848(SLOT_PTR(Man, task->unk2C), 0x32D8, 2);
                    man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                    if (man->unk9A & 0x300) {
                        man->unk350 = PTR_SLOT(D_8014B784);
                    }
                    if (man->unk9A & 0xC00) {
                        man->unk350 = PTR_SLOT(D_8014B804);
                    }
                    man->unk18 = 3;
                } else {
                    man->unk82 = 4;
                    func_800EB5E0(man, 1);
                }
            } else if (man->unk84 & 0x20) {
                if (D_8016B928 & 0x10) {
                    man->unk82 = 0x200;
                    func_8012F848(SLOT_PTR(Man, task->unk2C), 0x32D8, 2);
                    if (SLOT_PTR(Wall, man->unk348)->unk24 == 0xC4 || SLOT_PTR(Wall, man->unk348)->unk24 == 0xC6) {
                        man->unk350 = PTR_SLOT(D_8014C6D8);
                    } else {
                        man->unk350 = PTR_SLOT(D_8014C658);
                    }
                    man->unk18 = 3;
                } else {
                    man->unk82 = 4;
                    func_800EB5E0(man, 1);
                }
            } else if (man->unk84 & 0xC) {
                func_800EB948(man, 4);
            } else {
                man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                if (man->unk9A & 0x300) {
                    man->unk350 = PTR_SLOT(D_801470E8);
                }
                if (man->unk9A & 0xC00) {
                    man->unk350 = PTR_SLOT(D_801470F0);
                }
                if ((man->unkEF & 1) && func_801203D0(man)) {
                    man->unk82 = 1;
                    func_8012F848(man, func_80142E24(man) + 0x30B6, 2);
                    man->unk18 = 3;
                } else {
                    n = (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x80000) ? 0x2F64 : 0x2F57;
                    func_8012F848(man, n, 2);
                    man->unk18++;
                }
            }
        }
        break;
    case 2:
        func_8012C070(man, man->unk9A, 4.0f);
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
        if (man->unkA2 <= 0) {
            if ((task->unk20 & 8) && func_801203D0(man)) {
                man->unk82 = 1;
                n = (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x10000) ? -1 : 2;
            } else {
                n = 1;
            }
            func_8012F848(man, man->unkA6 + n, 0);
            man->unk18++;
        }
        break;
    case 3:
        if (man->unk82 & 0x3C3) {
            if (!(man->unk82 & 0x200)) {
                func_8012C070(man, man->unk9A, 4.0f);
            }
            func_8012C928(man, (man->unk84 & 0x40) ? 4.0f : 8.0f, 0, 0xFFFFE);
        }
        if (func_8012F660(task, 0)) {
            if (man->unk8A & 0x8000) {
                man->unk8A &= 0x7FFF;
                man->unk82 = 4;
                man->unkFC.y = 0.0f;
            }
        }
        break;
    case 4:
        func_8012F848(man, 0x2E30, 2);
        if (man->unkA2 <= 0) {
            n = 0;
            if (man->unk84 & 4) {
                side = 0;
            } else {
                side = 1;
            }
            for (i = 0; i < 3; i++) {
                if ((task->unk20 & 0xF00) == D_80146790[side][i]) {
                    n = 1;
                    break;
                }
            }
            func_8012F848(man, n + 0x2E31, 1);
            man->unk18++;
        }
        break;
    case 5:
        func_8012F660(task, 0);
        break;
    }
}
