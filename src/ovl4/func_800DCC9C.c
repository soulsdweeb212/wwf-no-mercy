#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef SceneNode Model;
typedef ModelPart Sprite;
#else
typedef struct Node {
    s32 flags;
} Node;

typedef struct Model {
    u8 pad0[0x14];
    Node *node;
    u8 pad18[0xDC - 0x18];
} Model;

typedef struct Sprite {
    u8 pad0[0x34];
} Sprite;
#endif

typedef struct SprParam {
    s16 x;
    s16 y;
    f32 ax;
    f32 ay;
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} SprParam;

typedef struct Fade {
    u32 command;
    u16 picture;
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

extern u16 D_80047EB0;
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_801589C0[4];
extern Sprite D_80158D30[4];
#endif
extern Fade D_80158E00[4];
extern u32 *D_80158E90;
extern u16 D_80158E94;

s32 func_800173C0(s32);
void func_80027A50(s32, s32);
void func_800DC75C(Sprite *, Fade *);
void func_800DC85C(Model *, Sprite *, SprParam *);

void func_800DCC9C(void) {
    SprParam p;
    u32 i;
    s32 busy = 0;
    u16 save;
    s32 sound;

    for (i = 0; i < 4; i++) {
        if (D_80158E00[i].steps != 0) {
            D_80158E00[i].x += (D_80158E00[i].xTo - D_80158E00[i].x) / D_80158E00[i].steps;
            D_80158E00[i].y += (D_80158E00[i].yTo - D_80158E00[i].y) / D_80158E00[i].steps;
            D_80158E00[i].alpha += (D_80158E00[i].alphaTo - D_80158E00[i].alpha) / D_80158E00[i].steps;
            D_80158E00[i].scaleX += (2.0 - D_80158E00[i].scaleX) / D_80158E00[i].steps;
            D_80158E00[i].scaleY += (1.5 - D_80158E00[i].scaleY) / D_80158E00[i].steps;
            if (D_80158E00[i].alpha != 0.0f) {
                p.x = D_80158E00[i].x;
                p.y = D_80158E00[i].y;
                p.ax = 0.5f;
                p.ay = 0.5f;
                p.sx = D_80158E00[i].scaleX;
                p.sy = D_80158E00[i].scaleY;
                p.a = D_80158E00[i].alpha;
                p.r = D_80158E00[i].r;
                p.g = D_80158E00[i].g;
                p.b = D_80158E00[i].b;
                func_800DC85C(&D_801589C0[i], &D_80158D30[i], &p);
#ifdef TARGET_PC
                D_801589C0[i].work->key &= ~0x80;
#else
                D_801589C0[i].node->flags &= ~0x80;
#endif
            } else {
#ifdef TARGET_PC
                D_801589C0[i].work->key |= 0x80;
#else
                D_801589C0[i].node->flags |= 0x80;
#endif
            }
            busy++;
            D_80158E00[i].steps--;
        }
    }
    if (D_80158E90 != NULL) {
        save = D_80047EB0;
        D_80047EB0 = 0;
        while (*D_80158E90 != 0 && D_80158E00[*D_80158E90 >> 30].steps == 0) {
            i = *D_80158E90 >> 30;
            if (*D_80158E90 & 0x70000FF) {
                D_80158E00[i].steps = (*D_80158E90 >> 24) & 7;
                if (D_80158E00[i].steps != 0) {
                    D_80158E00[i].steps = (D_80158E00[i].steps - 1) * 4 + 1;
                }
                D_80158E00[i].alphaTo = *D_80158E90;
                D_80158E00[i].xTo = ((*D_80158E90 >> 16) & 0xFF) * 2;
                D_80158E00[i].yTo = (*D_80158E90 >> 8) & 0xFF;
                if (*D_80158E90 & 0x10000000) {
                    D_80158E00[i].scaleX = 4.0f;
                }
                if (*D_80158E90 & 0x20000000) {
                    D_80158E00[i].scaleY = 3.0f;
                }
                if (D_80158E00[i].steps == 0) {
                    D_80158E00[i].alpha = D_80158E00[i].alphaTo;
                    D_80158E00[i].x = D_80158E00[i].xTo;
                    D_80158E00[i].y = D_80158E00[i].yTo;
                }
                D_80158E00[i].command = *D_80158E90;
                D_80158E90++;
            } else if ((*D_80158E90 & 0x38000000) == 0x38000000) {
                sound = func_800173C0((*D_80158E90 & 0x3FFF00) >> 8);
                if (*D_80158E90 & 0x400000) {
                    func_80027A50(sound, 0x1E);
                }
                D_80158E90++;
            } else {
#ifdef TARGET_PC
                if (D_801589C0[i].work->key & 0x80) {
#else
                if (D_801589C0[i].node->flags & 0x80) {
#endif
                    D_80158E00[i].picture = (*D_80158E90 & 0xFFFF00) >> 8;
                    if (*D_80158E90 & 0x8000000) {
                        D_80158E00[i].picture += D_80158E94;
                    }
                    func_800DC75C(&D_80158D30[i], &D_80158E00[i]);
                    D_80158E90++;
                } else {
#ifdef TARGET_PC
                    D_801589C0[i].work->key |= 0x80;
#else
                    D_801589C0[i].node->flags |= 0x80;
#endif
                    break;
                }
            }
        }
        D_80047EB0 = save;
        if (*D_80158E90 == 0 && busy == 0) {
            D_80158E90 = NULL;
        }
    }
}
