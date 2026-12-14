#include "common.h"

typedef struct { u8 p[0x18]; s32 st; u8 q[0x20]; s32 idx; u8 r[0x62]; s16 h; } Q;
typedef struct { u8 p[0x2C]; SLOT_OF(Q) q; } A;
typedef struct { u16 f; u8 pad[0xB2]; } E;
#ifdef TARGET_PC
/* PC: D_8016AE30 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE30 ((E *)(D_8016AE10 + 0x20))
#else
extern E D_8016AE30[];
#endif
void func_80141880(Q *, s32);
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012F848 */
void func_8012F848(Q *, s32, s32);
void func_8012C928(Q *, f32, s32, s32);
#endif
void func_80141D70(s32, s32, s32);
void func_800EB948(Q *, s32);
void func_80143750(A *a) {
    func_8012C928(SLOT_PTR(void, a->q), 4.0f, 0, 0xFFFFE);
    switch (SLOT_PTR(Q, a->q)->st) {
    case 0:
        func_8012F848(SLOT_PTR(void, a->q), 0x32A5, 3);
        if (SLOT_PTR(Q, a->q)->h <= 0) {
            D_8016AE30[SLOT_PTR(Q, a->q)->idx].f |= 0x100;
            func_80141880(SLOT_PTR(Q, a->q), 2);
            func_80141D70(SLOT_PTR(Q, a->q)->idx, 0, 0);
            func_800EB948(SLOT_PTR(Q, a->q), 1);
        }
        break;
    case 1:
        func_8012F848(SLOT_PTR(void, a->q), 0x32A6, 0);
        func_8012F660(a, 0);
        break;
    }
}
