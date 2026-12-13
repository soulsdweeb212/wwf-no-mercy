#include "common.h"

typedef struct Tgt { u8 p0[0x18]; s32 state; u8 p1[0x80 - 0x1C]; u16 f80; u16 pad82; u16 pad84; u16 f86; u8 p2[0xBC - 0x88]; s16 fBC; u8 p3[0xCC - 0xBE]; s16 fCC; u16 pad; s16 fD0; u8 p4[0xF0 - 0xD2]; u8 fF0; u8 p5[0x10C - 0xF1]; s32 f10C; u8 p6[0x120 - 0x110]; u8 f120[0x288 - 0x120]; u8 f288[0x10]; s32 f298; } Tgt;
typedef struct Obj { u8 p0[0x2C]; Tgt *f2C; Tgt *f30; } Obj;
extern s32 D_8014D1D8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4, func_8012C928 and func_8012E13C */
s32 func_800EB6D4(Tgt *, s32);
s32 func_8012C928(Tgt *, f32, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 and func_80131BD0 */
s32 func_8012EAC4(s32, f32, void *);
s32 func_80131BD0(Tgt *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Tgt *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132700 */
s16 func_80132700(void *, s32, s32);
#endif

void func_8010FD74(Obj *a) {
    a->f2C->f80 |= 0x20;
    switch (a->f2C->state) {
    case 0:
        a->f2C->f86 = 3;
        a->f2C->fCC = func_80132700(a->f2C->f120, a->f2C->f10C, 0);
        if (func_8012E294(a->f30->f10C, D_8014D1D8[a->f2C->fCC]) < 0x2AA) {
            a->f2C->fCC = (a->f2C->fCC - 1) & 3;
        }
        func_8012EAC4(D_8014D1D8[a->f2C->fCC], func_80131C40(a->f2C, 8), a->f2C->f288);
        a->f2C->f298 = func_8012E294(D_8014D1D8[a->f2C->fCC], a->f2C->f10C) / 6;
        a->f2C->fD0 = 6;
        a->f2C->state++;
    case 1:
        a->f2C->f86 |= 0x2000;
        a->f2C->f10C = func_8012E13C(a->f2C->f10C, a->f2C->f298);
        func_80131BD0(a->f2C, a->f2C->f288);
        func_8012C928(a->f2C, 1.0f, 0, 2);
        if (--a->f2C->fD0 <= 0) {
            a->f2C->f10C = D_8014D1D8[a->f2C->fCC];
            func_800EB6D4(a->f2C, 3);
            a->f2C->state = 2;
            a->f2C->fF0 &= 0xFD;
            a->f2C->fBC = 3;
        }
        break;
    }
}
