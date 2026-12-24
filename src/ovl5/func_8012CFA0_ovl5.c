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

void func_8012CFA0_ovl5(Scene *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    Out o;
    s32 n;
    f32 t;

    func_80011BD8(&o, arg0->unk4BC[arg1].unk2FE);
    n = (o.b[0xF] < o.b[0] ? o.b[0xF] - o.b[0xE] : o.b[0] - o.b[0xE]) + 1;
    if (n >= 2) {
        if (arg0->unk4BC[arg1].unk2F6 >= o.b[0xE] && arg0->unk4BC[arg1].unk2F6 <= o.b[0xF]) {
            t = 1.0f / n;
            arg0->unk4BC[arg1].unk254 += arg2 * t;
            arg0->unk4BC[arg1].unk258 += arg3 * t;
            arg0->unk4BC[arg1].unk25C += arg4 * t;
        }
    }
}
