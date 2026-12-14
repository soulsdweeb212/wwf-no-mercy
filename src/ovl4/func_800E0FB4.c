#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef ModelPart Sprite;
typedef SceneNode Model;
#else
typedef struct Sprite {
    u8 pad0[0x34];
} Sprite;

/* scene object; flags = its first work word */
typedef struct Model {
    u8 pad0[0x14];
    u32 *flags;
    u8 pad18[0xDC - 0x18];
} Model;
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

extern u16 D_80144B60[];
extern s16 D_80144C32[];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80153A88[];
extern Model D_80153C40[];
extern Sprite D_80153E00[][10];
extern Sprite D_80154210[][10];
#endif
extern s16 D_80154620;
extern s16 D_80154622;
extern s16 D_80154624[];
extern s16 D_80154628[];
extern s16 D_801594D0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s16);
#endif
void func_800DC85C(Model *out, Sprite *spr, SprParam *p);

void func_800E0FB4(s16 n) {
    SprParam p;
    s8 d[2];
    u32 i;

    if (D_801594D0 == 0) {
        if (n >= 1 && n <= 20) {
            if (D_80154622 != n) {
                func_800173C0(D_80144C32[n]);
            }
            D_80154622 = n;
            D_80154620 = 0;
            p.y = 12;
            p.ax = 0.5f;
            p.ay = 0.0f;
            p.sx = 1.0f;
            p.sy = 1.0f;
            p.r = 0xFF;
            p.g = 0xFF;
            p.b = 0xFF;
            p.a = 0;
            d[0] = n / 10;
            d[1] = n % 10;
            if (d[0] > 0) {
                for (i = 0; i < 2; i++) {
                    if (D_80154628[i] != d[i]) {
                        D_80154628[i] = d[i];
                        D_80154624[i] = i;
                        p.x = D_80144B60[D_80154624[i]];
                        func_800DC85C(&D_80153A88[i], &D_80153E00[i][D_80154628[i]], &p);
                        p.g = 0;
                        p.b = 0;
                        func_800DC85C(&D_80153C40[i], &D_80154210[i][D_80154628[i]], &p);
                    }
#ifdef TARGET_PC
                    D_80153A88[i].work->key &= ~0x80;
                    D_80153C40[i].work->key &= ~0x80;
#else
                    *D_80153A88[i].flags &= ~0x80;
                    *D_80153C40[i].flags &= ~0x80;
#endif
                }
            } else {
#ifdef TARGET_PC
                D_80153A88[0].work->key |= 0x80;
                D_80153C40[0].work->key |= 0x80;
#else
                *D_80153A88[0].flags |= 0x80;
                *D_80153C40[0].flags |= 0x80;
#endif
                if (D_80154628[1] != d[1]) {
                    D_80154628[1] = d[1];
                    D_80154624[1] = 2;
                    p.x = D_80144B60[D_80154624[1]];
                    func_800DC85C(&D_80153A88[1], &D_80153E00[1][D_80154628[1]], &p);
                    p.g = 0;
                    p.b = 0;
                    func_800DC85C(&D_80153C40[1], &D_80154210[1][D_80154628[1]], &p);
#ifdef TARGET_PC
                    D_80153A88[1].work->key &= ~0x80;
                    D_80153C40[1].work->key &= ~0x80;
#else
                    *D_80153A88[1].flags &= ~0x80;
                    *D_80153C40[1].flags &= ~0x80;
#endif
                }
            }
        }
    }
}
