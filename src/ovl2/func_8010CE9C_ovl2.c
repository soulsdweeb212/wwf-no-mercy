#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 w;
} Src;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 w;
} Dst;

extern Src D_801259AC[];
extern Dst D_8015C850[];

void func_8010CE9C_ovl2(s32 arg0, s32 arg1) {
    Src *s = &D_801259AC[arg1];
    Dst *d = &D_8015C850[arg0];

    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}
