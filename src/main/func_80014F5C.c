#include "common.h"

#ifdef TARGET_PC
typedef SceneNode Joint; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct Joint {
    struct Joint *parent;
    u8 pad4[0x14];
    u8 f18;
    u8 pad19[0xDC - 0x19];
} Joint;
#endif
typedef struct {
    Joint j[28];
} Model;
typedef struct {
    f32 x, y, z;
    u8 padC[0x7C - 0xC];
} Rot;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern Model D_80091CC0[];
#endif
extern s32 D_80097EC0;
#ifdef TARGET_PC
/* PC: these names are inside the object at D_800A1130. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1184 ((Rot (*)[23])(D_800A1130 + 0x54))
#define D_800A1200 ((Rot *)(D_800A1130 + 0xD0))
#else
extern Rot D_800A1184[][23];
extern Rot D_800A1200[];
#endif
extern f32 func_8000567C(f32);
extern void func_800151A0(Joint *, f32, f32, f32);

void func_80014F5C(s16 arg0)
{
#ifdef TARGET_PC
    Model *m = (Model *)D_80091CC0[arg0];
#else
    Model *m = &D_80091CC0[arg0];
#endif
    s32 n = arg0 * 23;
    u32 i;
    u32 k;
    s8 v;
    Joint *jp;

#ifdef TARGET_PC
    if (m->j[1].unk18 & 0x80) {
#else
    if (m->j[1].f18 & 0x80) {
#endif
        return;
    }
    if ((D_80097EC0 & 0x10000) && D_800A1200[n].y >= 90.0
        && (func_8000567C(D_800A1200[n].z) > 270.0 || func_8000567C(D_800A1200[n].x) > 280.0)) {
        v = 0;
        if (D_800A1200[n].z < -270.0) {
            v = 5;
        }
        for (i = 1; i < 20; i++) {
#ifdef TARGET_PC
            m->j[i].unk18 = v;
#else
            m->j[i].f18 = v;
#endif
        }
    } else {
        for (i = 1; i < 20; i++) {
            func_800151A0(&m->j[i], -D_800A1184[arg0][i].x, D_800A1184[arg0][i].y, D_800A1184[arg0][i].z);
        }
    }
#ifdef TARGET_PC
    m->j[4].unk18 = 0x80;
    m->j[22].unk18 = m->j[1].unk18;
    m->j[23].unk18 = m->j[2].unk18;
    m->j[24].unk18 = m->j[3].unk18;
    m->j[20].unk18 = m->j[5].unk18;
    m->j[21].unk18 = m->j[5].unk18;
#else
    m->j[4].f18 = 0x80;
    m->j[22].f18 = m->j[1].f18;
    m->j[23].f18 = m->j[2].f18;
    m->j[24].f18 = m->j[3].f18;
    m->j[20].f18 = m->j[5].f18;
    m->j[21].f18 = m->j[5].f18;
#endif
    for (k = 0; k < 3; k++) {
        jp = &m->j[k];
        if (jp[25].parent != NULL) {
#ifdef TARGET_PC
            jp[25].unk18 = jp[25].parent->unk18;
#else
            jp[25].f18 = jp[25].parent->f18;
#endif
        }
    }
}
