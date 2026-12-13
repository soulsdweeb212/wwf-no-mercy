#include "common.h"

typedef struct { u8 pad[0xC]; u16 t[3][4][4]; } T8009FDEC;
extern T8009FDEC D_8009FDEC;
typedef struct P_800EC990 { u8 pad[0x9E]; s16 id; } P;

#ifdef TARGET_PC /* on PC, void pointers: the callers pass pointers to record types of their own */
void func_800EC990(void *arg0, void *arg1, s32 kind) {
    P *a = arg0;
    P *b = arg1;
#else
void func_800EC990(P *a, P *b, s32 kind) {
#endif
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
