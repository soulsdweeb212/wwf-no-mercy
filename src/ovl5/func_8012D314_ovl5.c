#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150710 for a variable of its own; overlay 5's is D_80150710_ovl5. */
#define D_80150710 D_80150710_ovl5
#endif

typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x254];
    Vec unk254;
    u8 pad260[0xB8];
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
#ifdef TARGET_PC
/* PC: the move record is port_decls.h's MoveRecord (0x4C bytes), the type of D_80150710_ovl5 there. */
typedef MoveRecord Unk801506C0;
#else
typedef struct { u16 unk0; u16 unk2; u8 pad4[0x4C]; } Unk801506C0;
#endif
extern Unk801506C0 D_801506C0;
extern Unk801506C0 D_80150710;

u8 func_8012D314_ovl5(Scene *arg0, s32 arg1) {
    Unk801506C0 *p;
    Vec *v;

    p = &D_80150710;
    if (arg1 < 3) {
        p = &D_801506C0;
    }
    if (p->unk2 & 0x800) {
        v = &arg0->unk4BC[1].unk254;
    } else {
        v = &arg0->unk4BC[0].unk254;
    }
    switch (arg1) {
    case 0:
    case 3:
        if (v->x >= 205.0f || v->z >= 205.0f) {
            return 1;
        }
        break;
    case 1:
    case 4:
        if (230.0f - v->x <= 70.0f) {
            return 1;
        }
        break;
    case 2:
        if (200.0f - v->z <= 0.0f) {
            return 1;
        }
        break;
    }
    return 0;
}
