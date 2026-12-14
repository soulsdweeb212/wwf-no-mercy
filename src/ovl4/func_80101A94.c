#include "common.h"

typedef struct { u8 pad0[0x6C]; f32 f6C[4]; u8 pad7C[6]; u16 unk82; } SP;
typedef struct { u8 pad0[0x9E]; s16 unk9E; u8 padA0[0x6C]; s32 unk10C; u8 pad110[0x1D4]; SLOT_OF(s32) unk2E4; } SE;
typedef struct { u8 pad[0x1A6]; s16 v; u8 pad2[0x448 - 0x1A8]; } SQ;
extern SP *D_8015A6F0;
extern SE *D_8016B8E8;
#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C ((SQ *)((uptr)D_8008FA70 - 0xD4))
#else
extern SQ D_8008F99C[];
#endif
extern s16 D_8015A700[];
extern s32 D_8014D208[];
extern f64 D_8014FDB8;
extern f64 D_8014FDC0;
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

s32 func_80101A94(void) {
    s32 i;
    f64 lo, hi;
    if (D_8015A6F0->unk82 & 1) {
        if (SLOT_PTR(s32, D_8016B8E8->unk2E4)[0xE] & 0x1000000) {
            if (D_8015A700[D_8008F99C[D_8016B8E8->unk9E].v] + 0x3322 == 0x417C) {
                i = 0;
                lo = D_8014FDB8;
                hi = D_8014FDC0;
                for (; i < 4; i++) {
                    f64 f = D_8015A6F0->f6C[i];
                    if (lo < f) {
                        if (f < hi) {
                            if (func_8012E0DC(func_8012E294(D_8014D208[i], D_8016B8E8->unk10C)) < 0xAA)
                                return i;
                        }
                    }
                }
            }
        }
    }
    return -1;
}
