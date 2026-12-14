#include "common.h"

typedef struct S15D54 {
    s32 f0; s32 pad[4];
    struct S15D54 *f14;
    u8 f18;
} S15D54;
typedef struct T15D54 {
    u8 pad[0x2C];
    s16 f2C; s16 f2E; s32 f30; s32 f34;
} T15D54;
#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and WorkBlock, whose addresses take 8 bytes each. */
void func_80015D54(void *a) {
    SceneNode *p = a;

    p->unk18 = 0x80;
    p->parent = NULL;
    if (p->work != NULL) {
        p->work->vtx = NULL;
        p->work->vtxCount = 0;
        p->work->firstVtx = 0;
        p->work->dl = NULL;
    }
}
#else
void func_80015D54(void *a) {
    struct { s32 f0; s32 p[4]; T15D54 *f14; u8 f18; } *p = a;
    p->f18 = 0x80;
    p->f0 = 0;
    if (p->f14 != NULL) {
        p->f14->f30 = 0;
        p->f14->f2C = 0;
        p->f14->f2E = 0;
        p->f14->f34 = 0;
    }
}
#endif

extern s8 D_80076278[];
extern s16 D_80070D12[];
extern s16 D_80076270[];
extern u8 D_80091DB4[];
extern s32 func_80014E44();
s16 func_800159FC(s16 a, s16 b);



extern u8 D_800A8BD4[];
extern f32 D_80076CC0[];
extern f32 D_80076CD0[];
extern s16 D_80076CE0[];
extern s16 D_80076CE8[];

