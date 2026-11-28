#include "common.h"

typedef struct { s32 mask; s32 idx; } FBIn;
typedef struct { s16 id; s8 flag; s8 pad; } FBOut;
typedef struct { u8 pad[0x38]; u32 bits; } FBInfo;
typedef struct { FBInfo *info; u8 pad[0x354]; } FBPlayer;
typedef struct { u32 flags; u8 pad[0x20]; } FBEnt;
typedef struct { u8 pad[0x60]; FBEnt e[1]; u8 pad2[0x4D10 - 0x60 - 0x24]; } FBRow;
extern FBPlayer D_80159C74[];
extern FBRow D_800AA050[];

s32 func_800FB184(s32 arg0, s32 arg1, FBOut *arg2, FBIn *arg3) {
    s32 i;
    s32 n;
    s32 unused[1];

    n = 0;
    for (i = 0; i < arg1; i++) {
        if (arg3[i].mask == 0) {
            arg2[n].id = arg3[i].idx;
            if (D_800AA050[arg0].e[arg3[i].idx].flags & 0x8000) {
                arg2[n].flag = 1;
            } else {
                arg2[n].flag = 0;
            }
            n++;
        } else if (D_80159C74[arg0].info->bits & arg3[i].mask) {
            arg2[n].id = arg3[i].idx;
            if (D_800AA050[arg0].e[arg3[i].idx].flags & 0x8000) {
                arg2[n].flag = 1;
            } else {
                arg2[n].flag = 0;
            }
            n++;
        }
    }
    if (n == 0) {
        arg2->id = -1;
    }
    return n;
}
