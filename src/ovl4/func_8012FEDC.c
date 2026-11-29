#include "common.h"

typedef struct { f32 x, y, z; } V3f;
typedef struct { V3f v; u8 pad[0x70]; } Sub7C;
typedef struct { u8 pad[0x94]; V3f v[20]; u8 pad2[0x358 - 0x94 - 0xF0]; } E358;
extern Sub7C D_800A1184[][23];
extern E358 D_80159A10[];

void func_8012FEDC(void)
{
    s32 i, j;
    for (i = 0; i < 4; i++) {
        for (j = 1; j < 20; j++) {
            D_80159A10[i].v[j] = D_800A1184[i][j].v;
        }
        D_80159A10[i].v[1].x = (D_800A1184[i][1].v.x + D_800A1184[i][22].v.x) * 0.5;
        D_80159A10[i].v[1].y = (D_800A1184[i][1].v.y + D_800A1184[i][22].v.y) * 0.5;
        D_80159A10[i].v[1].z = (D_800A1184[i][1].v.z + D_800A1184[i][22].v.z) * 0.5;
    }
}
