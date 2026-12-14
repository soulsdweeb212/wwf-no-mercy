#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u8 steps;
    u8 alphaTo;
    s16 xTo;
    s16 yTo;
    f32 alpha;
    f32 x;
    f32 y;
    f32 scaleX;
    f32 scaleY;
    u8 r;
    u8 g;
    u8 b;
} Fade;

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef ModelPart Quad;
typedef SceneNode Model;
#else
typedef struct {
    u8 pad0[0x34];
} Quad;

typedef struct {
    u8 pad0[0xDC];
} Model;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_801589C0[4];
extern Quad D_80158D30[4];
#endif
extern Fade D_80158E00[4];

void func_800DC260(Quad *, u16);
void func_800DC3F8(Model *);

void func_800DCA68(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        D_80158E00[i].steps = 0;
        D_80158E00[i].unk4 = 0;
        D_80158E00[i].alpha = 0.0f;
        D_80158E00[i].x = 240.0f;
        D_80158E00[i].y = 120.0f;
        D_80158E00[i].alphaTo = 0;
        D_80158E00[i].xTo = 240;
        D_80158E00[i].yTo = 120;
        D_80158E00[i].scaleX = 2.4f;
        D_80158E00[i].scaleY = 1.8f;
        D_80158E00[i].r = 0xFF;
        D_80158E00[i].g = 0xFF;
        D_80158E00[i].b = 0xFF;
        func_800DC260(&D_80158D30[i], 2);
        func_800DC3F8(&D_801589C0[i]);
    }
}
