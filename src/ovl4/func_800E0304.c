#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef ModelPart Sprite;
typedef SceneNode Model;
#else
typedef struct Sprite {
    u8 pad0[0x34];
} Sprite;

typedef struct Node {
    u32 flags;
} Node;

/* scene object */
typedef struct Model {
    u8 pad0[0x14];
    Node *node;
    u8 pad18[0xDC - 0x18];
} Model;
#endif

typedef struct SprPair {
    Model *spr;
    Sprite *tex;
} SprPair;

extern s32 D_80097EC0;
extern s32 D_800A9950;
#ifdef TARGET_PC /* on PC, pointers: each entry is the address of a command list for func_800DCC74 */
extern void *D_80144B14[];
extern void *D_80144B34[];
#else
extern s32 D_80144B14[];
extern s32 D_80144B34[];
#endif
extern u16 D_80144B60[];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80153788;
extern Model D_80153868;
extern Sprite D_80153914[];
extern Sprite D_801539B4[];
#endif
extern s16 D_80153A84;
extern s16 D_80153A86;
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
extern s16 D_8015462C;
extern s16 D_8015462E;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCC74 */
void func_800DCC74(s32);
#endif
s32 func_800DD340(SprPair *, f32, s16);
s32 func_800DD5F4(SprPair *, f32, s16, s16);
void func_800E0A0C(s16 *);
void func_800E0D20(s16);
s32 func_80117F14(s32);
s32 func_80119240(void);
s32 func_80119258(s32);
s32 func_80131BA0(void);

void func_800E0304(void) {
    SprPair pair[2];
    s16 v[4];
    u32 i;

    if (func_80131BA0()) {
#ifdef TARGET_PC
        D_80153788.work->key |= 0x80;
        D_80153868.work->key |= 0x80;
#else
        D_80153788.node->flags |= 0x80;
        D_80153868.node->flags |= 0x80;
#endif
    } else if (D_80153A84 > 0) {
#ifdef TARGET_PC
        D_80153788.work->key &= ~0x80;
        D_80153868.work->key &= ~0x80;
#else
        D_80153788.node->flags &= ~0x80;
        D_80153868.node->flags &= ~0x80;
#endif
        pair[0].spr = &D_80153788;
#ifdef TARGET_PC
        pair[0].tex = &D_80153948[D_80153A84 - 1];
#else
        pair[0].tex = &D_80153914[D_80153A84];
#endif
        pair[1].spr = &D_80153868;
#ifdef TARGET_PC
        pair[1].tex = &D_801539E8[D_80153A84 - 1];
#else
        pair[1].tex = &D_801539B4[D_80153A84];
#endif
        if (func_800DD340(pair, 10.0f, D_80153A86) == 0) {
            D_80153A86++;
        } else {
            D_80153A84 = 0;
        }
    }

    if (func_80131BA0()) {
        for (i = 0; i < 2; i++) {
#ifdef TARGET_PC
            D_80153A88[i].work->key |= 0x80;
            D_80153C40[i].work->key |= 0x80;
#else
            D_80153A88[i].node->flags |= 0x80;
            D_80153C40[i].node->flags |= 0x80;
#endif
        }
    } else {
        if (D_80154622 >= 10) {
#ifdef TARGET_PC
            D_80153A88[0].work->key &= ~0x80;
            D_80153C40[0].work->key &= ~0x80;
#else
            D_80153A88[0].node->flags &= ~0x80;
            D_80153C40[0].node->flags &= ~0x80;
#endif
            pair[0].spr = &D_80153A88[0];
            pair[0].tex = &D_80153E00[0][D_80154628[0]];
            pair[1].spr = &D_80153C40[0];
            pair[1].tex = &D_80154210[0][D_80154628[0]];
            func_800DD5F4(pair, D_80144B60[D_80154624[0]], D_80154620, D_80154622);
        }
        if (D_80154622 > 0) {
#ifdef TARGET_PC
            D_80153A88[1].work->key &= ~0x80;
            D_80153C40[1].work->key &= ~0x80;
#else
            D_80153A88[1].node->flags &= ~0x80;
            D_80153C40[1].node->flags &= ~0x80;
#endif
            pair[0].spr = &D_80153A88[1];
            pair[0].tex = &D_80153E00[1][D_80154628[1]];
            pair[1].spr = &D_80153C40[1];
            pair[1].tex = &D_80154210[1][D_80154628[1]];
            if (func_800DD5F4(pair, D_80144B60[D_80154624[1]], D_80154620, D_80154622) == 0) {
                D_80154620++;
            } else {
                D_80154622 = 0;
                D_80154620 = -1;
            }
        }
    }

    if (D_8015462E > 0) {
        D_8015462E--;
    } else if ((u16) D_8015462C < 8) {
        if (D_80097EC0 & 0x4000) {
            func_800DCC74(D_80144B34[D_8015462C]);
        } else {
            func_800DCC74(D_80144B14[D_8015462C]);
        }
        D_8015462C = -1;
    }

    if (D_800A9950 & 0x80000) {
        if (D_80097EC0 & 0x9000) {
            for (i = 0; i < 4; i++) {
                v[i] = func_80117F14(i);
            }
        } else {
            for (i = 0; i < 2; i++) {
                v[i] = func_80117F14(i * 2) + func_80117F14(i * 2 + 1);
            }
        }
        func_800E0A0C(v);
    }
    if (D_800A9950 & 0x100000) {
        func_800E0D20(func_80119240());
    } else if (D_80097EC0 & 0x4000) {
        if (D_80097EC0 & 0x4000000) {
            for (i = 0; i < 4; i++) {
                v[i] = func_80119258(i);
            }
            func_800E0A0C(v);
        } else {
            func_800E0D20(func_80119258(0));
        }
    }
}
