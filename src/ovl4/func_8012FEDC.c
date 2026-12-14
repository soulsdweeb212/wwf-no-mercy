#include "common.h"

typedef struct { f32 x, y, z; } V3f;
typedef struct { V3f v; u8 pad[0x70]; } Sub7C;
typedef struct { u8 pad[0x94]; V3f v[20]; u8 pad2[0x358 - 0x94 - 0xF0]; } E358;
#ifdef TARGET_PC
/* PC: D_800A1184 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1184 ((Sub7C (*)[23])(D_800A1130 + 0x54))
#else
extern Sub7C D_800A1184[][23];
#endif
#ifdef TARGET_PC
/* PC: the rows of D_80159990. The N64 code names them by D_80159A10, the field at 0x80 of row 0. */
typedef struct { u8 pad[0x114]; V3f v[20]; u8 pad2[0x358 - 0x114 - 0xF0]; } E358PC;
extern E358PC D_80159990[];
#define D_80159A10 D_80159990
#else
extern E358 D_80159A10[];
#endif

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
