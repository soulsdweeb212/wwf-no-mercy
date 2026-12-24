#include "common.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x254];
    Vec unk254;
    s32 unk260;
    u8 pad264[0x92];
    s16 unk2F6;
    u8 pad2F8[6];
    s16 unk2FE;
    u8 pad300[0x18];
} Man;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x6F8]; /* N64 +0x000 */
    Man *unk4BC;    /* N64 +0x4BC */
} Scene;
_Static_assert(offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
} Scene;
#endif
typedef struct { s32 ofs; u8 b[0x17]; } Out;
typedef struct { Vec v; u8 padC[0xB18]; } EntB24;
void func_80011BD8(Out *, s16);
extern s16 D_8015075C[];
#ifdef TARGET_PC
/* PC: D_800A1200 is +0xD0 of the first of the four records at D_800A1130 (port_decls.h, WrestlerRecord), as overlay 1
 * reaches it (func_800E5F64_ovl1); the PC reaches the records from their start. */
extern WrestlerRecord D_800A1130[];
#else
extern EntB24 D_800A1200[];
#endif

void func_8012D0E8_ovl5(Scene *arg0, s32 arg1, u8 arg2) {
    Vec pos;
    Out o;
    f32 lim;
    f32 dx;
    f32 dz;
    s32 i;
    s32 j;

    lim = 150.0f;
    if (arg2) {
        lim = 180.0f;
    }
    if (D_8015075C[0] == 0x1C) {
        return;
    }
    for (i = 0; i < arg1; i++) {
#ifdef TARGET_PC
        /* PC: wrestler i's position, through his record (above). */
        pos.x = D_800A1130[i].x;
        pos.y = D_800A1130[i].y;
        pos.z = D_800A1130[i].z;
#else
        pos = D_800A1200[i].v;
#endif
        dx = dz = 0.0f;
        if (pos.x < -lim) {
            dx = (pos.x + lim) * 0.25f;
        } else if (lim < pos.x) {
            dx = (pos.x - lim) * 0.25f;
        }
        if (pos.z < -lim) {
            dz = (pos.z + lim) * 0.25f;
        } else if (lim < pos.z) {
            dz = (pos.z - lim) * 0.25f;
        }
        func_80011BD8(&o, arg0->unk4BC[i].unk2FE);
        if (arg0->unk4BC[i].unk2F6 < o.b[0xD] && o.b[0xD] != 0) {
            for (j = 0; j < arg1; j++) {
                arg0->unk4BC[j].unk254.x -= dx;
                arg0->unk4BC[j].unk254.z -= dz;
            }
        } else {
            arg0->unk4BC[i].unk254.x -= dx;
            arg0->unk4BC[i].unk254.z -= dz;
        }
    }
}
