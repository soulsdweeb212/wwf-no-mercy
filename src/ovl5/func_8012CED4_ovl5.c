#include "common.h"

typedef struct {
    u8 pad0[0x2F6];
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
void func_80011BD8(Out *, s16);

u8 func_8012CED4_ovl5(Scene *arg0, s32 arg1) {
    Out o;

    func_80011BD8(&o, arg0->unk4BC[arg1].unk2FE);
    if (o.b[4] == 0 || o.b[4] == 0xFF) {
        return 0;
    }
    if (arg0->unk4BC[arg1].unk2F6 == o.b[4] + 1) {
        return 1;
    }
    return 0;
}
