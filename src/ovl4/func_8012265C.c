#include "common.h"

typedef struct { s32 pad0[8]; s32 unk20; } S310;
typedef struct { u8 pad0[0x70]; u32 unk70; u32 unk74; u8 pad78[0x12]; u16 unk8A; u8 pad8C[0x80]; s32 unk10C; } SB;
typedef struct { u8 pad0[0x82]; u16 unk82; u8 pad84[0x284]; s16 unk308; u8 pad30A[6]; SLOT_OF(S310) unk310; } SA;
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(void *, void *);
#endif

void func_8012265C(SA *a, SB *b, s32 c) {
    s32 s0;
    s32 t;
    b->unk8A &= 0xFFFD;
    if (c == 0) {
        switch (a->unk308) {
        case 0x3D:
        case 0xDB:
        case 0x10D:
        case 0x10E:
        case 0x10F:
        case 0x116:
            s0 = func_8012E13C(*(s32 *)((u8 *)a + 0x10C), 0x800);
            break;
        case 0xCF:
            if (SLOT_PTR(S310, a->unk310)->unk20 & 0x100000) {
                s0 = func_8012E13C(*(s32 *)((u8 *)a + 0x10C), 0x800);
                break;
            }
        default:
            if (a->unk82 & 0x400) {
                s0 = func_8012E13C(*(s32 *)((u8 *)a + 0x10C), 0x800);
            } else {
                s0 = *(s32 *)((u8 *)a + 0x10C);
            }
            break;
        }
    } else {
        s0 = *(s32 *)((u8 *)a + 0x10C);
    }
    t = func_8012E294(func_8012EA9C((u8 *)a + 0x120, (u8 *)b + 0x120), s0);
    if (func_8012E0DC(func_8012E294(b->unk10C, func_8012E13C(s0, t / 2))) < 0x400) {
        b->unk8A |= 2;
        b->unk70 |= 0x10000;
        b->unk74 |= 0x2000000;
    }
}
