#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s16 x, z; } Pt;
typedef struct {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    s16 unkA0;
    char padA2[0x5A];
    Vec3f pos;
} E;
extern u32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_80159628;
extern Pt D_80146474[][9];
extern Pt D_80146528[];
extern Pt D_80146538[];
extern Pt D_80146548[];
extern Pt D_80146558[];

void func_80115E54(E *e) {
    if (e->unkA0 == -1) {
        e->pos.x = 0.0f;
        e->pos.y = 0.0f;
        e->pos.z = 0.0f;
        e->unk82 |= 4;
    } else if (D_80159628 >= 0x14) {
        s32 k = (D_80097EC0 >> 12) & 2;
        s32 row = D_80159628 - 0x14;
        s32 z;
        if (D_80097EC0 & 0x20000) {
            k = 6;
        }
        e->pos.x = D_80146474[row][k + e->unk9E].x;
        z = D_80146474[row][k + e->unk9E].z;
        e->pos.y = 0.0f;
        e->unk82 |= 4;
        e->pos.z = z;
    } else {
        if (D_80097EC0 & 0x1000) {
            s32 z;
            e->pos.x = D_80146528[e->unk9E].x;
            z = D_80146528[e->unk9E].z;
            e->unk82 |= 1;
            e->pos.z = z;
        }
        if (D_80097EC0 & 0x22000) {
            if (e->unk9E == 2 && (D_80097EC0 & 0x20000)) {
                s32 z;
                e->pos.x = D_80146528[1].x;
                z = D_80146528[1].z;
                e->unk82 |= 1;
                e->pos.z = z;
            } else if (D_800A9950 & 0x40) {
                s32 z;
                e->pos.x = D_80146548[e->unk9E].x;
                z = D_80146548[e->unk9E].z;
                e->unk82 |= 1;
                e->pos.z = z;
            } else {
                e->pos.x = D_80146538[e->unk9E].x;
                e->pos.z = D_80146538[e->unk9E].z;
                if (e->unk9E & 1) {
                    e->unk82 |= 2;
                } else {
                    e->unk82 |= 1;
                }
            }
        }
        if (D_80097EC0 & 0xC000) {
            s32 z;
            e->pos.x = D_80146558[e->unk9E].x;
            z = D_80146558[e->unk9E].z;
            e->unk82 |= 1;
            e->pos.z = z;
        }
    }
}
