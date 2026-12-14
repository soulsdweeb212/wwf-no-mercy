#include "common.h"

typedef struct { u8 p[0x18]; s32 st; u8 q[0x88]; s16 h; } Q;
typedef struct { u8 p[0x2C]; SLOT_OF(Q) q; } A;
void func_80141880(Q *, s32);
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
void func_8012F848(Q *, s32, s32);
void func_80134420(Q *, s32, s32);
#endif
s32 func_801356A4(Q *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(void);
#endif
void func_80143840(A *a) {
    switch (SLOT_PTR(Q, a->q)->st) {
    case 0:
#ifdef TARGET_PC
        /* PC: the N64 call passes no argument: a->q is still in a0, where the callee reads it. The PC passes it. */
        func_8012F848(SLOT_PTR(void, a->q), func_80142E24((u8 *)SLOT_PTR(Q, a->q)) + 0x30AD, 2);
#else
        func_8012F848(a->q, func_80142E24() + 0x30AD, 2);
#endif
        func_80134420(SLOT_PTR(void, a->q), 0, 0);
        SLOT_PTR(Q, a->q)->st++;
    case 1:
        if (func_801356A4(SLOT_PTR(Q, a->q), 0) != 0) {
            SLOT_PTR(Q, a->q)->st++;
        }
        return;
    case 2:
        if (SLOT_PTR(Q, a->q)->h == 10) {
            func_80141880(SLOT_PTR(Q, a->q), 2);
        }
        func_8012F660(a, 0);
        break;
    }
}
