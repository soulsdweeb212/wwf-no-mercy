#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u8 pad264[0x92];
    s16 unk2F6;
    u8 pad2F8[6];
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    u8 pad30C[0xC];
} Man;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x6F8]; /* N64 +0x000 */
    Man *unk4BC;    /* N64 +0x4BC */
    u8 pad4C0[0x8]; /* N64 +0x4C0 */
    s32 unk4C4[4];  /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
    u8 pad4C0[4];
    s32 unk4C4[4];
} Scene;
#endif
extern s16 D_8015075C[];
extern s16 D_80150762[];

void func_8012AD00_ovl5(Scene *arg0, s32 arg1, s16 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, s16 arg7, s16 arg8) {
    arg0->unk4C4[arg1] = 0x80;
    arg0->unk4BC[arg1].unk308 = 0x80;
    arg0->unk4BC[arg1].unk254 = arg4;
    arg0->unk4BC[arg1].unk258 = arg5;
    arg0->unk4BC[arg1].unk25C = arg6;
    arg0->unk4BC[arg1].unk260 = arg7;
    arg0->unk4BC[arg1].unk2FE = arg8;
    arg0->unk4BC[arg1].unk2F6 = 0;
    arg0->unk4BC[arg1].unk300 = 0;
    D_8015075C[arg1] = arg2;
    D_80150762[arg1] = 0;
}
