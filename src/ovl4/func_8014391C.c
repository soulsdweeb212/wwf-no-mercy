#include "common.h"

typedef struct O { char p[0x18]; s32 k; char q[0x84-0x1C]; s16 w; s16 x; } O;
typedef struct S { char p[0x2C]; SLOT_OF(O) o; } S;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(void *, s32, s32, s32);
#endif
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(void *, s32, s32);
#endif
void func_80141880(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(void);
#endif
void func_8014391C(S *s) {
#ifdef TARGET_PC
    /* PC: 0x40800000 is the bits of 4.0f, which the N64 passes in a1. The PC must pass the float itself. */
    func_8012C928(SLOT_PTR(void, s->o), 4.0f, 0, 0xFFFFE);
#else
    func_8012C928(s->o, 0x40800000, 0, 0xFFFFE);
#endif
    switch (SLOT_PTR(O, s->o)->k) {
    case 0:
#ifdef TARGET_PC
        /* PC: the N64 call passes no argument: s->o is still in a0, where the callee reads it. The PC passes it. */
        func_8012F848(SLOT_PTR(void, s->o), func_80142E24((u8 *)SLOT_PTR(O, s->o)) + 0x30E3, 3);
#else
        func_8012F848(s->o, func_80142E24() + 0x30E3, 3);
#endif
        SLOT_PTR(O, s->o)->k++;
        break;
    case 1:
        if (*(s16 *)((char *)SLOT_PTR(O, s->o) + 0xA4) == 0xE) func_80141880(SLOT_PTR(void, s->o), 3);
        func_8012F660(s, 0);
        break;
    }
}
