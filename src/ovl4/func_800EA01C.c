#include "common.h"

typedef struct { char p0[0x18]; s32 state; char p1c[0x80]; u16 f9C; s16 f9E; char pa0[0x12]; s16 fB2; } E;
typedef struct { char p0[0x22]; u16 f22; char p24[8]; E *f2C; struct { char p[0xEE]; u8 fEE; } *f30; } A;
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
    func_8012CA7C(a->f2C, a->f30, 0, 0);
    switch (a->f2C->state) {
    case 0:
        func_80134420(a->f2C, a->f30, 0);
        func_8012F848(a->f2C, 0x2E70, 2);
        a->f2C->state++;
    case 1:
        if (func_801356A4(a->f2C, 0)) {
            if (func_8012253C(a->f2C)) {
                a->f2C->f9C |= 0x10;
            } else if (a->f30->fEE & 4) {
                a->f2C->fB2 = 0x1E;
            } else {
                a->f2C->fB2 = 0x5A;
            }
            a->f2C->state++;
        }
        break;
    case 2:
        if (a->f2C->f9C & 0x10) {
            a->f2C->f9C |= 2;
            func_800EC698(a->f2C, a->f2C->f9E, 0xB9);
            a->f2C->state++;
        } else if (a->f22 & 0xC000) {
            a->f2C->f9C |= 2;
            if (a->f22 & 0x8000) t = 0xB7; else t = 0xB8;
            func_800EC698(a->f2C, a->f2C->f9E, t);
            a->f2C->state++;
        } else if (--a->f2C->fB2 < 0) {
            a->f2C->f9C |= 4;
        }
        break;
    case 3:
        func_8012F848(a->f2C, func_80130878(a->f2C, 0), 2);
        a->f2C->state++;
        break;
    case 4:
        func_8012F660(a, 0x2480);
        break;
    }
}
