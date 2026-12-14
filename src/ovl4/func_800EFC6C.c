#include "common.h"

#ifdef TARGET_PC
/* PC: SLOT_OF and SLOT_PTR need a name for the type that the field points to. */
typedef struct { u8 p[0x24]; u16 n; } P348;
#endif
typedef struct Inner {
    u8 pad0[0x18]; s32 state;
    u8 pad1[0x84-0x1C]; u16 flags;
    u8 pad2[0xA4-0x86]; s16 v;
    u8 pad3[0xCC-0xA6]; s16 w;
    u8 pad4[0xF7-0xCE]; u8 b;
    u8 pad5[0x2F0-0xF8]; u8 lo; u8 hi;
#ifdef TARGET_PC
    u8 pad6[0x348-0x2F2]; SLOT_OF(P348) ptr;
#else
    u8 pad6[0x348-0x2F2]; struct { u8 p[0x24]; u16 n; } *ptr;
#endif
} Inner;
typedef struct Outer { u8 pad[0x2C]; SLOT_OF(Inner) i; } Outer;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
void func_8012C00C(void *, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, f32, s32, s32);
#endif
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(void *, s32, s32);
#endif

void func_800EFC6C(Outer *o) {
    switch (SLOT_PTR(Inner, o->i)->state) {
    case 0:
        func_8012F848(SLOT_PTR(Inner, o->i), 0x3237, 3);
        SLOT_PTR(Inner, o->i)->state++;
        break;
    case 1:
        func_8012C00C(SLOT_PTR(Inner, o->i), 2.0f);
        if (SLOT_PTR(Inner, o->i)->v <= SLOT_PTR(Inner, o->i)->hi) {
            if ((func_8012C928(SLOT_PTR(Inner, o->i), 4.0f, 0, 2) & 0xFFFF) && !(SLOT_PTR(Inner, o->i)->flags & 1)
                && SLOT_PTR(Inner, o->i)->v >= SLOT_PTR(Inner, o->i)->lo && SLOT_PTR(Inner, o->i)->v <= SLOT_PTR(Inner, o->i)->hi) {
                SLOT_PTR(Inner, o->i)->flags |= 1;
                SLOT_PTR(Inner, o->i)->b |= 1;
                SLOT_PTR(Inner, o->i)->w = SLOT_PTR(P348, SLOT_PTR(Inner, o->i)->ptr)->n - 1;
            }
        }
        if (SLOT_PTR(Inner, o->i)->v > SLOT_PTR(Inner, o->i)->hi) {
            SLOT_PTR(Inner, o->i)->b &= 0xFE;
            func_8012C928(SLOT_PTR(Inner, o->i), 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(o, 0);
        break;
    }
}
