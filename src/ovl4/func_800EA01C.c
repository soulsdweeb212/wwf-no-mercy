#include "common.h"

typedef struct { char p0[0x18]; s32 state; char p1c[0x80]; u16 f9C; s16 f9E; char pa0[0x12]; s16 fB2; } E;
#ifdef TARGET_PC
/* PC: SLOT_OF and SLOT_PTR need a name for the type that the field points to. */
typedef struct { char p[0xEE]; u8 fEE; } F30;
typedef struct { char p0[0x22]; u16 f22; char p24[8]; SLOT_OF(E) f2C; SLOT_OF(F30) f30; } A;
#else
typedef struct { char p0[0x22]; u16 f22; char p24[8]; E *f2C; struct { char p[0xEE]; u8 fEE; } *f30; } A;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C, func_8012F848 and func_80134420 */
void func_8012CA7C(E *, void *, s32, s32);
void func_80134420(E *, void *, s32);
void func_8012F848(E *, s32, s32);
#endif
s32 func_801356A4(E *, s32);
s32 func_8012253C(E *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 and func_80130878 */
void func_800EC698(E *, s32, s32);
s32 func_80130878(E *, s32);
#endif
void func_8012F660(A *, s32);

void func_800EA01C(A *a) {
    s32 t;
    func_8012CA7C(SLOT_PTR(E, a->f2C), SLOT_PTR(F30, a->f30), 0, 0);
    switch (SLOT_PTR(E, a->f2C)->state) {
    case 0:
        func_80134420(SLOT_PTR(E, a->f2C), SLOT_PTR(F30, a->f30), 0);
        func_8012F848(SLOT_PTR(E, a->f2C), 0x2E70, 2);
        SLOT_PTR(E, a->f2C)->state++;
    case 1:
        if (func_801356A4(SLOT_PTR(E, a->f2C), 0)) {
            if (func_8012253C(SLOT_PTR(E, a->f2C))) {
                SLOT_PTR(E, a->f2C)->f9C |= 0x10;
            } else if (SLOT_PTR(F30, a->f30)->fEE & 4) {
                SLOT_PTR(E, a->f2C)->fB2 = 0x1E;
            } else {
                SLOT_PTR(E, a->f2C)->fB2 = 0x5A;
            }
            SLOT_PTR(E, a->f2C)->state++;
        }
        break;
    case 2:
        if (SLOT_PTR(E, a->f2C)->f9C & 0x10) {
            SLOT_PTR(E, a->f2C)->f9C |= 2;
            func_800EC698(SLOT_PTR(E, a->f2C), SLOT_PTR(E, a->f2C)->f9E, 0xB9);
            SLOT_PTR(E, a->f2C)->state++;
        } else if (a->f22 & 0xC000) {
            SLOT_PTR(E, a->f2C)->f9C |= 2;
            if (a->f22 & 0x8000) t = 0xB7; else t = 0xB8;
            func_800EC698(SLOT_PTR(E, a->f2C), SLOT_PTR(E, a->f2C)->f9E, t);
            SLOT_PTR(E, a->f2C)->state++;
        } else if (--SLOT_PTR(E, a->f2C)->fB2 < 0) {
            SLOT_PTR(E, a->f2C)->f9C |= 4;
        }
        break;
    case 3:
        func_8012F848(SLOT_PTR(E, a->f2C), func_80130878(SLOT_PTR(void, a->f2C), 0), 2);
        SLOT_PTR(E, a->f2C)->state++;
        break;
    case 4:
        func_8012F660(a, 0x2480);
        break;
    }
}
