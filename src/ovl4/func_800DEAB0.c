#include "common.h"

typedef struct { u8 idx, b1, b2, b3; char pad4[4]; u16 w, h; } Slot;
typedef struct { u16 w, h; s32 x, y; f32 sx, sy; u8 r, g, b, a; } Sprite;
#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef SceneNode Big;
typedef ModelPart Small;
#else
typedef struct { char d[0xDC]; } Big;
typedef struct { char d[0x34]; } Small;
#endif
extern s32 D_80097EC0;
extern u16 D_80144B78[], D_80144BD0[], D_80144BD8[], D_80144BE0[], D_80144BE8[];
extern Slot D_80154638[];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Big D_80154668[], D_80155198[], D_80155B50[];
extern Small D_80154AA8[], D_80155508[], D_80155EC0[];
#endif
extern u8 D_80154B78[];
extern u16 D_80158E96, D_80158E98;
void func_800DC85C(Big *, Small *, Sprite *);

void func_800DEAB0(void) {
    u32 i;
    Sprite s;

    if (D_80097EC0 & 0x1000) {
        D_80154638[0].idx = 1;
        D_80154638[1].idx = 3;
        D_80154638[2].idx = 2;
        D_80154638[3].idx = 0;
    } else if (D_80097EC0 & 0x28000) {
        D_80154638[1].idx = 1;
        D_80154638[2].idx = 3;
        D_80154638[0].idx = 0;
        D_80154638[3].idx = 2;
    } else {
        for (i = 0; i < D_80158E98; i++) {
            D_80154638[i].idx = i;
        }
    }
    for (i = 0; i < D_80158E98; i++) {
        D_80154638[i].b1 = 0;
        D_80154638[i].b2 = 0;
        D_80154638[i].b3 = 0;
        D_80154638[i].w = D_80144BD0[D_80154638[i].idx & 3];
        D_80154638[i].h = D_80144BD8[D_80154638[i].idx & 3];
        s.w = D_80154638[i].w;
        s.h = D_80154638[i].h;
        s.x = 0;
        s.y = 0;
        s.sx = 1.0f;
        s.sy = 1.0f;
        s.r = 0xFF;
        s.g = 0xFF;
        s.b = 0xFF;
        s.a = 0xFF;
        func_800DC85C(&D_80154668[i], &D_80154AA8[i], &s);
        s.w = D_80144BE0[D_80154638[i].idx & 3];
        s.h = D_80144BE8[D_80154638[i].idx & 3];
        s.sx = 0.95f;
        s.sy = 0.6f;
        func_800DC85C(&D_80155B50[i], &D_80155EC0[i], &s);
        D_80154B78[i] = 0x14;
        s.w = D_80144B78[D_80154638[i].idx & 3];
        s.h = D_80154638[i].h;
        s.x = 0;
        s.y = 0;
        s.sx = 2.0f;
        s.sy = 1.0f;
        s.r = 0xFF;
        s.g = 0xFF;
        s.b = 0xFF;
        s.a = 0xFF;
        func_800DC85C(&D_80155198[i], &D_80155508[i], &s);
    }
    D_80158E96 = 0;
}
