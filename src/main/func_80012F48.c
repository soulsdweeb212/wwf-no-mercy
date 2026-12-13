#include "common.h"

typedef struct {
    f32 cur[3];
    f32 pos[3];
    f32 vel[3];
    f32 tgt[3];
    u8 pad30[0x7C - 0x30];
} Bone;

f32 func_8000567C(f32);
f32 func_80011270(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011324 */
f32 func_80011324(f32, f32);
#endif
extern s8 D_80047F0C[];
extern f32 D_80047FF8[];
extern const f64 D_80055BE8;
extern Bone D_800A1130[][23];

void func_80012F48(s16 id, s16 speed, u16 flags) {
    u32 i;
    f32 x, y, z;
    Bone *b;

    if (speed == 0 && !(flags & 4)) {
        x = D_800A1130[id][1].tgt[0];
        z = D_800A1130[id][1].tgt[2];
        for (i = 1; i < 20; i++) {
            b = &D_800A1130[id][i];
            b->tgt[0] -= x;
            b->tgt[2] -= z;
        }
        if (flags & 8) {
            y = D_800A1130[id][1].tgt[1];
            for (i = 1; i < 20; i++) {
                b = &D_800A1130[id][i];
                b->tgt[1] -= y;
            }
        }
    }
    for (i = 1; i < 20; i++) {
        b = &D_800A1130[id][i];
        if (D_80047F0C[i] == 0) {
            b->pos[0] += (b->tgt[0] - b->pos[0]) * D_80047FF8[speed];
            b->pos[1] += (b->tgt[1] - b->pos[1]) * D_80047FF8[speed];
            b->pos[2] += (b->tgt[2] - b->pos[2]) * D_80047FF8[speed];
        }
        b->vel[0] = func_80011324(b->cur[0], b->vel[0]);
        b->vel[1] = func_80011324(b->cur[1], b->vel[1]);
        b->vel[2] = func_80011324(b->cur[2], b->vel[2]);
        if (func_8000567C(b->vel[0]) > D_80055BE8 && func_8000567C(b->vel[2]) > D_80055BE8) {
            b->vel[0] = func_80011270(b->vel[0] + 180.0f);
            b->vel[2] = func_80011270(b->vel[2] + 180.0f);
        }
        b->cur[0] += b->vel[0] * D_80047FF8[speed];
        b->cur[1] += b->vel[1] * D_80047FF8[speed];
        b->cur[2] += b->vel[2] * D_80047FF8[speed];
    }
}
