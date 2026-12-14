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
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x44];
    s32 unk60;
    char pad64[0x1C];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[0xE];
    u16 unk94;
    char pad96[0x4];
    u16 unk9A;
    char pad9C[0x6];
    s16 unkA2;
    char padA4[0x2];
    s16 unkA6;
    char padA8[0x24];
    s16 unkCC;
    char padCE[0x1B];
    u8 unkE9;
    char padEA[0x5];
    u8 unkEF;
    char padF0[0x1F4];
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
} Man;                          /* 0x358 */

typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s32 D_80097EC0;
/* NULL-ended wall lists */
extern Seg *D_801470E8[];
extern Seg *D_801470F0[];
extern Seg *D_80147E28[];
extern Seg *D_80147E30[];
extern Seg *D_8014BD0C[];
extern Seg *D_8014CFE4[];
extern Seg *D_8014D064[];

s32 func_8011CD3C(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(Man *, s32);
#endif
s32 func_80120398(Man *);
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

/* state 6E: through the ropes */
void func_8011E748(Task *task) {
    Man *man = SLOT_PTR(Man, task->unk2C);
    s32 n;

    if (!(man->unk82 & 0x400)) {
        man->unk82 |= 0x1000;
    }
    switch (man->unk18) {
    case 0:
        if (man->unk82 & 2) {
            if (man->unk84 & 0xC) {
                man->unk82 = 4;
                n = 0;
                if (!(man->unk60 & 1)) {
                    n = 1;
                }
                func_8012F848(man, n + 0x2E33, 2);
                man->unk18 = 4;
            } else {
                func_8012F848(man, 0x2F60, 2);
                man->unk18 = 3;
                man->unkCC = man->unk60;
            }
            break;
        }
        if (func_80120398(man)) {
            man->unk84 |= 1;
        } else {
            func_80141880(man, 0);
        }
        if (D_80097EC0 & 0x10000) {
            man->unk82 = 0x400;
            n = 0x3203;
        } else {
            n = func_80130364(task, 1, 0);
        }
        func_8012F848(man, n, 2);
        func_80134420(man, SLOT_PTR(Man, task->unk30), 0);
        man->unk18++;
        /* fallthrough */
    case 1:
        man->unk80 |= 1;
        if (func_801356A4(man, 0)) {
            if (man->unk82 & 0x400) {
                man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                if (man->unk9A & 0x300) {
                    man->unk350 = PTR_SLOT(D_8014CFE4);
                }
                if (man->unk9A & 0xC00) {
                    man->unk350 = PTR_SLOT(D_8014D064);
                }
                SLOT_PTR(Man, task->unk2C)->unk18 = 3;
            } else if (man->unk82 & 0x3C0) {
                func_8012F848(man, 0x32D9, 2);
                man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                if (man->unk82 & 0x40) {
                    if (man->unk9A & 0x300) {
                        man->unk350 = PTR_SLOT(D_80147E28);
                    }
                    if (man->unk9A & 0xC00) {
                        man->unk350 = PTR_SLOT(D_80147E30);
                    }
                } else if (man->unk82 & 0x80) {
                    man->unk350 = PTR_SLOT(D_8014BD0C);
                }
                man->unk18 = 3;
            } else {
                man->unk9A = func_8012ED58(&SLOT_PTR(Wall, man->unk348)->unk18);
                if (man->unk9A & 0x300) {
                    man->unk350 = PTR_SLOT(D_801470E8);
                }
                if (man->unk9A & 0xC00) {
                    man->unk350 = PTR_SLOT(D_801470F0);
                }
                if ((man->unkEF & 1) && (man->unk84 & 1)) {
                    func_8012F848(man, func_80142E24(man) + 0x30BA, 2);
                    man->unk18 = 3;
                } else {
                    if (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x10000) {
                        n = 0x2F53;
                    } else if (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x80000) {
                        n = 0x2F61;
                    } else if (func_8011CD3C(man) >= 0x80 && (SLOT_PTR(Looks, man->unk2E4)->unk34 & 0x38000)) {
                        n = 0x2F50;
                    } else {
                        n = 0x2F4D;
                    }
                    func_8012F848(man, n, 2);
                    man->unk18++;
                }
            }
        }
        break;
    case 2:
        func_8012C928(man, 8.0f, 0, 0xFFFFE);
        if (man->unkA2 <= 0) {
            if ((man->unk94 & 1) || (func_80120398(man) && (task->unk20 & 8)) || (!func_801203D0(man) && (man->unkE9 & 3))) {
                n = 2;
            } else {
                n = 1;
            }
            func_8012F848(man, man->unkA6 + n, 0);
            man->unk18++;
        }
        break;
    case 3:
        if (!(man->unk82 & 0x200)) {
            func_8012C070(man, man->unk9A, 4.0f);
        }
        if (man->unk82 & 0x4C7) {
            func_8012C928(man, 4.0f, 0, 2);
        }
        if (func_8012F660(task, 0)) {
            if (man->unk82 & 0x400) {
                func_8011D05C(man, -0xA);
            }
        }
        break;
    case 4:
        func_8012F660(task, 0);
        break;
    }
}
