#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150768 for a variable of its own; overlay 5's is D_80150768_ovl5. */
#define D_80150768 D_80150768_ovl5
#endif

typedef struct {
    u8 pad0[0x2F2];
    s16 unk2F2;
    u8 pad2F4[2];
    s16 unk2F6;
    u8 pad2F8[0x20];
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
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011A54 */
s16 func_80011A54(s16);
#endif
extern s16 D_8015075C[];
extern u8 D_80150768;

u8 func_8012C6BC_ovl5(Scene *arg0, s32 arg1) {
    s32 skip;
    s32 frame;

    if (D_8015075C[0] == 0x1C) {
        return 0;
    }
    skip = D_80150768 != 0;
    D_80150768 = 0;
    if (D_8015075C[arg1] == 1 && arg0->unk4BC[arg1].unk2F6 >= 10) {
        return 1;
    }
    frame = arg0->unk4BC[arg1].unk2F6;
    return frame >= func_80011A54(arg0->unk4BC[arg1].unk2F2) - skip;
}
