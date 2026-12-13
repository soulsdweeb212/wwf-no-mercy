#include "common.h"

typedef struct { u8 p[0x18]; s32 st; u8 q[0x20]; s32 idx; u8 r[0x62]; s16 h; } Q;
typedef struct { u8 p[0x2C]; Q *q; } A;
typedef struct { u16 f; u8 pad[0xB2]; } E;
extern E D_8016AE30[];
void func_80141880(Q *, s32);
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012F848 */
void func_8012F848(Q *, s32, s32);
void func_8012C928(Q *, f32, s32, s32);
#endif
void func_80141D70(s32, s32, s32);
void func_800EB948(Q *, s32);
void func_80143750(A *a) {
    func_8012C928(a->q, 4.0f, 0, 0xFFFFE);
    switch (a->q->st) {
    case 0:
        func_8012F848(a->q, 0x32A5, 3);
        if (a->q->h <= 0) {
            D_8016AE30[a->q->idx].f |= 0x100;
            func_80141880(a->q, 2);
            func_80141D70(a->q->idx, 0, 0);
            func_800EB948(a->q, 1);
        }
        break;
    case 1:
        func_8012F848(a->q, 0x32A6, 0);
        func_8012F660(a, 0);
        break;
    }
}
