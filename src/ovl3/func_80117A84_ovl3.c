#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    s16 unk4;
    u16 unk6;
    s32 unk8;
} Pg;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

s32 func_800DD2C8_ovl1(s32, s32);
void func_800DD438_ovl1(Pg *);
void func_800DE058_ovl1(Gfx **, s32);
void func_800DE14C_ovl1(Gfx **, s32);
void func_800DE1E0_ovl1(Gfx **, s32);
void func_800E20C4_ovl1(u8 *);
void func_800F28CC_ovl1(Gfx **);
void func_8011649C_ovl3(Gfx **, s32, s32, s32);
void func_80117714_ovl3(Gfx **, s32, s32, s32);
extern s32 D_800F295C;
extern s32 D_801056A0;
extern Pg *D_8010581C;
extern s32 D_80106260;
extern Gfx *D_80106540;
extern u8 D_8010654C[];
extern s32 D_80106614;
extern s32 D_80149FB0;
extern u8 D_F36C8[];

/* func_80117A84_ovl3 - name: buildMenuLayer(gfx, fade)
 *
 * Builds the frame's display list of the menus and gives it to the scene node D_80106530 (its +0x10, D_80106540; its
 * matrix at +0x1C from func_800E20C4_ovl1): the fade (func_800DE14C_ovl1), each of the 0x60 page slots D_8010581C that
 * is still visible (func_80117714_ovl3, fading it by its speed and freeing it once gone), overlay 1's overlays
 * (func_800DE058_ovl1, func_800F28CC_ovl1), the match card when D_80106260 is set, and the end of the list. Flips the
 * frame's half D_80149FB0 of the vertex buffers.
 *
 * Worth knowing:
 *   - Overlay 2's func_801075DC_ovl2 does the same for the opening.
 */
void func_80117A84_ovl3(Gfx **arg0, s32 arg1) {
    Gfx *g = *arg0;
    Pg *p;
    s32 i;
    s32 fade;

    D_80149FB0 ^= 1;
    D_80106540 = g;
    func_800E20C4_ovl1(D_8010654C);
    fade = arg1;
    if (fade >= 0x100) {
        fade = 0xFF;
    }
    if (fade < -0xFF) {
        func_800DE14C_ovl1(&g, -0x100);
    } else if (fade < 0) {
        func_800DE14C_ovl1(&g, fade);
    }
    GW(g++, 0xDE000000, D_F36C8);
    for (i = 0, p = D_8010581C; i < 0x60; i++, p++) {
        if (p->unk0 != 0) {
            if (p->unk4 > 0) {
                if (p->unk8 == 0 && (p->unk6 & 8)) {
                    p->unk4 = 0;
                }
                func_80117714_ovl3(&g, p->unk0, p->unk4, p->unk6);
                p->unk4 -= func_800DD2C8_ovl1(p->unk6, 0x10);
                if (p->unk4 < 0) {
                    p->unk4 = 0;
                }
            } else {
                if (p->unk4 < -4) {
                    func_800DD438_ovl1(p);
                }
                p->unk4--;
            }
            p->unk8 = 0;
        }
    }
    if (fade > 0) {
        func_800DE14C_ovl1(&g, fade);
    } else if (fade < -0xFF) {
        func_800DE14C_ovl1(&g, -0x100 - fade);
    }
    if (D_80106614 != 0) {
        func_800DE058_ovl1(&g, D_80106614);
    }
    func_800F28CC_ovl1(&g);
    if (fade > 0) {
        func_800DE14C_ovl1(&g, fade);
    } else if (fade < -0xFF) {
        func_800DE14C_ovl1(&g, -0x100 - fade);
    }
    if (D_80106260 != 0) {
        func_8011649C_ovl3(&g, 0, 0xFF, 0xFF);
    }
    if (D_800F295C != 0) {
        func_800DE1E0_ovl1(&g, 0);
    }
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
    D_801056A0 = 0;
}
