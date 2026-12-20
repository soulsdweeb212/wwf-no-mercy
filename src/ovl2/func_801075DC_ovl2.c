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
void func_80107368_ovl2(Gfx **, s32, s32, s32);
void func_80108038_ovl2(Gfx **, s32, u8 *, u8 *);
void func_80108494_ovl2(Gfx **, s32, s32, s32);
u8 *func_8010CB24_ovl2(s32);
u8 *func_8010CBA0_ovl2(u8 *);
extern s32 D_80097EC0;
extern s32 D_800A957C;
extern s32 D_800F295C;
extern s32 D_801056A0;
extern Pg *D_8010581C;
extern s32 D_80106260;
extern u8 D_80106263;
extern s32 D_80106370;
extern s32 D_80106614;
extern Gfx *D_80133AB0;
extern u8 D_80133ABC[];
extern s32 D_8015CD14;
extern s32 D_8015CD4C[2];
extern u8 D_F36C8[];
extern u8 D_F3780[];

/* func_801075DC_ovl2 - name: buildTextLayer(gfx, fade, screenGroup)
 *
 * Builds the display list of overlay 2's front layer for this frame and gives it to the scene node D_80133AA0 (its
 * +0x10, named D_80133AB0): the background picture pair of D_8015CD4C (func_80108494_ovl2), fades (func_800DE14C_ovl1),
 * the 0x60 page slots of D_8010581C (drawMenuPage, func_80107368_ovl2, draws each slot's page while its alpha is above
 * 0, the alpha falling by func_800DD2C8_ovl1; a slot faded out for more than four frames is freed,
 * func_800DD438_ovl1), and, when D_80106260 asks for it, the wrestler's name screen (func_80108038_ovl2).
 *
 * Terms:
 *   page slot   a menu page on screen with its alpha and flags.
 *
 * Worth knowing:
 *   - The names come from func_8010CB24_ovl2, which returns the record of a wrestler and costume (inferred: its
 *     first bytes are the name).
 *   - fade: negative fades from black, above 0 to black (func_800DE14C_ovl1), clamped to 0xFF (inferred).
 */
void func_801075DC_ovl2(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *g = *arg0;
    Pg *p;
    s32 i;
    u8 *a;
    s32 fade;

    D_80133AB0 = g;
    func_800E20C4_ovl1(D_80133ABC);
    fade = arg1;
    if (fade >= 0x100) {
        fade = 0xFF;
    }
    GW(g++, 0xDE000000, D_F36C8);
    if (D_8015CD4C[0] >= 0) {
        GW(g++, 0xDE000000, D_F3780);
        func_80108494_ovl2(&g, D_8015CD4C[0], D_8015CD4C[1], D_8015CD14);
        D_8015CD4C[0] = -1;
    }
    if (fade < -0xFF) {
        func_800DE14C_ovl1(&g, -0x100);
    } else if (fade < 0) {
        func_800DE14C_ovl1(&g, fade);
    }
    if (D_80106614 != 0) {
        func_800DE058_ovl1(&g, D_80106614);
    }
    func_800F28CC_ovl1(&g);
    for (i = 0, p = D_8010581C; i < 0x60; i++, p++) {
        if (p->unk0 != 0) {
            if (p->unk4 > 0) {
                if (p->unk8 == 0 && (p->unk6 & 8)) {
                    p->unk4 = 0;
                }
                func_80107368_ovl2(&g, p->unk0, p->unk4, p->unk6);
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
    if (D_80106260 & 0xFF) {
        i = D_80106260 >> 8;
        GW(g++, 0xDE000000, D_F36C8);
        GW(g++, 0xDE000000, D_F3780);
        if ((D_80097EC0 & 0x80000) && (((D_80097EC0 & 0x1000) && arg2 == 2) || ((D_80097EC0 & 0x28000) && arg2 == 3))) {
            func_80108038_ovl2(&g, D_80106263 | 0x200, func_8010CB24_ovl2(i), NULL);
        } else if ((D_800A957C & 1) && D_80106370 == -1) {
            a = func_8010CB24_ovl2(i);
            func_80108038_ovl2(&g, D_80106263 | 0x100, a, func_8010CBA0_ovl2(func_8010CB24_ovl2(i + 2)));
        } else {
            func_80108038_ovl2(&g, D_80106263, func_8010CB24_ovl2(i), NULL);
        }
    }
    if (fade > 0) {
        func_800DE14C_ovl1(&g, fade);
    } else if (fade < -0xFF) {
        func_800DE14C_ovl1(&g, -0x100 - fade);
    }
    if (D_800F295C != 0) {
        func_800DE1E0_ovl1(&g, 0);
    }
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
    D_801056A0 = 0;
}
