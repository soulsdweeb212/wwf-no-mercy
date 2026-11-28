#include "common.h"

typedef struct Joint {
    struct Joint *parent;
    u8 pad4[0x14];
    u8 f18;
    u8 pad19[0xDC - 0x19];
} Joint;
typedef struct {
    Joint j[28];
} Model;
typedef struct {
    f32 x, y, z;
    u8 padC[0x7C - 0xC];
} Rot;
extern Model D_80091CC0[];
extern s32 D_80097EC0;
extern Rot D_800A1184[][23];
extern Rot D_800A1200[];
extern f32 func_8000567C(f32);
extern void func_800151A0(Joint *, f32, f32, f32);

void func_80014F5C(s16 arg0)
{
    Model *m = &D_80091CC0[arg0];
    s32 n = arg0 * 23;
    u32 i;
    u32 k;
    s8 v;
    Joint *jp;

    if (m->j[1].f18 & 0x80) {
        return;
    }
    if ((D_80097EC0 & 0x10000) && D_800A1200[n].y >= 90.0
        && (func_8000567C(D_800A1200[n].z) > 270.0 || func_8000567C(D_800A1200[n].x) > 280.0)) {
        v = 0;
        if (D_800A1200[n].z < -270.0) {
            v = 5;
        }
        for (i = 1; i < 20; i++) {
            m->j[i].f18 = v;
        }
    } else {
        for (i = 1; i < 20; i++) {
            func_800151A0(&m->j[i], -D_800A1184[arg0][i].x, D_800A1184[arg0][i].y, D_800A1184[arg0][i].z);
        }
    }
    m->j[4].f18 = 0x80;
    m->j[22].f18 = m->j[1].f18;
    m->j[23].f18 = m->j[2].f18;
    m->j[24].f18 = m->j[3].f18;
    m->j[20].f18 = m->j[5].f18;
    m->j[21].f18 = m->j[5].f18;
    for (k = 0; k < 3; k++) {
        jp = &m->j[k];
        if (jp[25].parent != NULL) {
            jp[25].f18 = jp[25].parent->f18;
        }
    }
}
