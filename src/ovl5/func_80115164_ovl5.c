#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150408 for a variable of its own; overlay 5's is D_80150408_ovl5. */
#define D_80150408 D_80150408_ovl5
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
s32 func_80145754_ovl5();

#ifdef TARGET_PC
/* PC: the three bytes are port_decls.h's Ovl5Vec3b, the type of D_80150408_ovl5. */
typedef Ovl5Vec3b Vec3b;
#else
typedef struct {
    s8 x;
    s8 y;
    s8 z;
} Vec3b;
#endif

typedef struct {
    char pad0[0x2E8];
    Vec3b unk2E8;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them: its page rows
 * and pointers are larger on the PC. The N64 view's s32 at +0x4C0 is Ovl5Scene's address unk4C0, which this file
 * does not use. */
typedef struct {
    char pad0[0x6F8];   /* N64 +0x000 */
    Man *unk4BC;        /* N64 +0x4BC */
    char pad4C0[8];     /* N64 +0x4C0 */
    s32 unk4C4;         /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x4BC];
    Man *unk4BC;
    s32 unk4C0;
    s32 unk4C4;
} Scene;
#endif

extern Vec3b D_80150408;
extern s32 D_801056DC;

void func_80115164_ovl5(Scene *arg0) {
    func_801409D4_ovl5(1, 0xC, 0, 0x80, 0, 1);
    func_80145754_ovl5();
    arg0->unk4C4 = 0x80;
    arg0->unk4BC->unk2E8 = D_80150408;
    D_801056DC = 0;
}
