#include "common.h"

typedef struct { s32 x; s32 p; s32 y; s32 z; s32 q; } E14;
typedef struct { s32 a; s32 b; s32 pad[11]; } E34;
extern s8 D_800484E0[4];
extern s32 D_800484EC;
extern s8 D_80076588[];
extern s8 D_80076590[][4];
extern E14 D_800767E4[][4];
extern E34 D_800A4070[][28];
void bcopy(s32, s32, s32);

void func_80017190(s16 arg0) {
    u32 i;
    if (D_800484EC != 0) {
        for (i = 0; i < 4; i++) {
            bcopy(D_800A4070[arg0][D_800484E0[i]].a, D_800767E4[arg0][i].y, D_800767E4[arg0][i].x);
            bcopy(D_800A4070[arg0][D_800484E0[i]].b, D_800767E4[arg0][i].z, 0x200);
            D_80076588[arg0] = 0;
            D_80076590[arg0][i] = -1;
        }
    }
}
