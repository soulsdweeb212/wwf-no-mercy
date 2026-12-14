#include "common.h"

#ifdef TARGET_PC
/* PC: the same text on more lines, because the macros of port.h make it long. */
typedef struct Tgt {
    u8 p0[0x18]; s32 state; u8 p1[0x84 - 0x1C]; u16 f84; u16 f86; u8 p2[0x9E - 0x88]; s16 f9E; u8 p3[2]; s16 fA2;
    u8 p4[0xB2 - 0xA4]; s16 fB2; s16 fB4; u8 p5[0xEE - 0xB6]; u8 fEE; u8 p6[0x10C - 0xEF]; s32 f10C;
    u8 p7[0x298 - 0x110]; s32 f298; u8 p8[0x348 - 0x29C]; SLOT_OF(struct Pos) f348;
} Tgt;
#else
typedef struct Tgt { u8 p0[0x18]; s32 state; u8 p1[0x84 - 0x1C]; u16 f84; u16 f86; u8 p2[0x9E - 0x88]; s16 f9E; u8 p3[2]; s16 fA2; u8 p4[0xB2 - 0xA4]; s16 fB2; s16 fB4; u8 p5[0xEE - 0xB6]; u8 fEE; u8 p6[0x10C - 0xEF]; s32 f10C; u8 p7[0x298 - 0x110]; s32 f298; u8 p8[0x348 - 0x29C]; struct Pos *f348; } Tgt;
#endif
typedef struct Pos { u8 p0[0x18]; f32 x; u8 p1[4]; f32 z; } Pos;
typedef struct Obj { u8 p0[0x22]; u16 f22; u8 p1[0x2C - 0x24]; SLOT_OF(Tgt) f2C; SLOT_OF(Tgt) f30; } Obj;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80017780 */
s32 func_80017780(s16, s16);
#endif
s16 func_800EE4D4(Pos *);
s16 func_8011241C(Tgt *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 and func_8012E13C */
s32 func_801128C8(Tgt *, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
s32 func_8012ED34(f32, f32);
#endif
s32 func_8012F660(Obj *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
s32 func_8012F848(Tgt *, s32, s32);
#endif
s32 func_80132C30(Tgt *, s32, s32);

void func_800E6424(Obj *a) {
    Tgt *t = SLOT_PTR(Tgt, a->f2C);
    s32 id;
    switch (t->state) {
    case 0:
        func_8012F848(t, 0x2EE5, 3);
        t->f298 = func_8012E294(func_8012ED34(SLOT_PTR(struct Pos, t->f348)->x, SLOT_PTR(struct Pos, t->f348)->z), t->f10C) / 6;
        t->fB2 = 0;
        t->state++;
    case 1:
        t->fB2++;
        if (t->fB2 < 7) t->f10C = func_8012E13C(t->f10C, t->f298);
        if (!(t->f86 & 0x80) && ((t->fEE & 4) || !(SLOT_PTR(Tgt, a->f30)->fEE & 4))) {
            if (!(t->f84 & 1) && (a->f22 & 0xC030)) {
                t->f84 |= 1;
                if (func_801128C8(t, 0, 3)) t->f84 |= 2;
            }
        }
        if (t->fA2 <= 0) {
            if (t->f84 & 2) { id = 0x2EE4; t->state = 3; }
            else { id = 0x2EE3; t->state++; }
            func_8012F848(t, id, 3);
            func_80017780(t->f9E, func_800EE4D4(SLOT_PTR(struct Pos, t->f348)));
        }
        break;
    case 2:
        if (func_8012F660(a, 0x24C)) {
            t->fB4 = func_8011241C(t, 0, 4);
            func_80132C30(t, 0, 0);
        }
        break;
    case 3:
        func_8012F660(a, 0x45);
        break;
    }
}
