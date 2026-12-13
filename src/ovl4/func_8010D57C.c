#include "common.h"

typedef struct { u8 p0[0xC]; s16 unkC; } A6F0;
typedef struct { u8 p0[0x48]; s32 unk48; u8 p4C[0x120 - 0x4C]; f32 x; u8 p124[4]; f32 z; } Obj;
typedef struct { u8 p0[0x82]; u16 unk82; } Obj2;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4(s32, Obj *);
#endif
extern s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E2D8 and func_8012ED0C */
extern s32 func_8012E2D8(Obj *, Obj *);
extern f32 func_8012ED0C(f32, f32);
#endif
extern Obj *D_80159618;
extern A6F0 *D_8015A6F0;
extern Obj *D_8016B720;
extern Obj *D_8016B8E8;

void func_8010D57C(void) {
    if (D_8016B8E8->unk48 < 5) {
        D_8015A6F0->unkC = 0x800;
        if (func_8012ED0C(D_80159618->x - D_8016B8E8->x, D_80159618->z - D_8016B8E8->z) < 80.0f
            && (func_8012E2D8(D_8016B8E8, D_80159618) & 2)
            && (((Obj2 *)D_80159618)->unk82 & 1)
            && func_8012E040(0x1F4) != 0) {
            D_8015A6F0->unkC = 0x4000;
        }
        if (func_8012ED0C(D_8016B720->x - D_8016B8E8->x, D_8016B720->z - D_8016B8E8->z) < 80.0f
            && (func_8012E2D8(D_8016B8E8, D_8016B720) & 2)
            && (((Obj2 *)D_8016B720)->unk82 & 1)
            && func_8012E040(0x1F4) != 0) {
            D_8015A6F0->unkC = 0x4000;
        }
    } else {
#ifdef TARGET_PC
        /* PC: the N64 call passes a second argument in a1, which func_800FCEB4 overwrites before it reads it. */
        func_800FCEB4(0);
#else
        func_800FCEB4(0, D_8016B8E8);
#endif
    }
}
