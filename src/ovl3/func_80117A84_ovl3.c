#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    s16 unk4;
    u16 unk6;
    s32 unk8;
} Pg;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

s32 func_800DD2C8_ovl1(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD438_ovl1 (it takes a MenuPageSlot *) */
void func_800DD438_ovl1(Pg *);
#endif
void func_800DE058_ovl1(Gfx **, s32);
void func_800DE14C_ovl1(Gfx **, s32);
void func_800DE1E0_ovl1(Gfx **, s32);
#ifdef TARGET_PC
/* PC: the type of func_800E20C4_ovl1's definition: it builds a matrix at the address it is given. */
void func_800E20C4_ovl1(void *m);
#else
void func_800E20C4_ovl1(u8 *);
#endif
void func_800F28CC_ovl1(Gfx **);
void func_8011649C_ovl3(Gfx **, s32, s32, s32);
#ifdef TARGET_PC
/* PC: func_80117714_ovl3 takes the page it draws as a MenuPage *, as its PC definition does. */
void func_80117714_ovl3(Gfx **gfx, MenuPage *page, s32 alpha, s32 flags);
#else
void func_80117714_ovl3(Gfx **, s32, s32, s32);
#endif
extern s32 D_800F295C;
extern s32 D_801056A0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8010581C (a MenuPageSlot *) */
extern Pg *D_8010581C;
#endif
extern s32 D_80106260;
#ifdef TARGET_PC
/* PC: these two names are fields of overlay 3's scene node D_80106530 (port_decls.h, port.h's SceneNode), which
 * func_8011388C_ovl3 sets up: its display list (+0x10) and its first matrix (+0x1C). */
#define D_80106540 (D_80106530.dl)
#define D_8010654C (D_80106530.local)
#else
extern Gfx *D_80106540;
extern u8 D_8010654C[];
#endif
extern s32 D_80106614;
extern s32 D_80149FB0;
#ifndef TARGET_PC /* on PC, port_decls.h declares overlay 1's list D_800F36C8 */
extern u8 D_F36C8[];
#endif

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
#ifdef TARGET_PC
/* PC: the page slots D_8010581C are MenuPageSlots (port_decls.h), which the N64 file reads through its view Pg (unk0
 * the page, unk4 the alpha, unk6 the flags, unk8 asked), as in overlay 2's func_801075DC_ovl2; a command that calls a
 * display list holds the list's address whole (port.h). */
void func_80117A84_ovl3(Gfx **arg0, s32 arg1) {
    Gfx *g = *arg0;
    MenuPageSlot *slot;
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
    port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call overlay 1's list D_800F36C8 */
    for (i = 0, slot = D_8010581C; i < 0x60; i++, slot++) {
        if (slot->page != NULL) {
            if (slot->alpha > 0) {
                if (slot->asked == 0 && (slot->flags & 8)) {
                    slot->alpha = 0;
                }
                func_80117714_ovl3(&g, slot->page, slot->alpha, slot->flags);
                slot->alpha -= func_800DD2C8_ovl1(slot->flags, 0x10);
                if (slot->alpha < 0) {
                    slot->alpha = 0;
                }
            } else {
                if (slot->alpha < -4) {
                    func_800DD438_ovl1(slot);
                }
                slot->alpha--;
            }
            slot->asked = 0;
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
#else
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
#endif
