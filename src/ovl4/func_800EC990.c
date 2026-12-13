#include "common.h"

typedef struct { u8 pad[0xC]; u16 t[3][4][4]; } T8009FDEC;
extern T8009FDEC D_8009FDEC;
typedef struct P_800EC990 { u8 pad[0x9E]; s16 id; } P;

void func_800EC990(P *a, P *b, s32 kind) {
    switch (kind) {
    case 0:
        if (D_8009FDEC.t[0][a->id][a->id] < 0xFFFF) D_8009FDEC.t[0][a->id][a->id]++;
        if (D_8009FDEC.t[0][a->id][b->id] < 0xFFFF) D_8009FDEC.t[0][a->id][b->id]++;
        break;
    case 1:
        if (D_8009FDEC.t[1][a->id][a->id] < 0xFFFF) D_8009FDEC.t[1][a->id][a->id]++;
        if (D_8009FDEC.t[1][a->id][b->id] < 0xFFFF) D_8009FDEC.t[1][a->id][b->id]++;
        break;
    case 2:
        if (D_8009FDEC.t[2][a->id][a->id] < 0xFFFF) D_8009FDEC.t[2][a->id][a->id]++;
        if (D_8009FDEC.t[2][a->id][b->id] < 0xFFFF) D_8009FDEC.t[2][a->id][b->id]++;
        break;
    }
}
