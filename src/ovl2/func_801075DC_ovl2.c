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
/* PC: func_800E20C4_ovl1 with the type of its definition: it builds a matrix at the address it is given.
 * func_80107368_ovl2 takes the page that it draws as a MenuPage *, and func_80108038_ovl2 the two texts it draws by
 * their keys (MenuKey), as their PC definitions do. */
void func_800E20C4_ovl1(void *matrix);
void func_80107368_ovl2(Gfx **gfx, MenuPage *page, s32 alpha, s32 flags);
void func_80108038_ovl2(Gfx **arg0, s32 arg1, MenuKey name, MenuKey secondName);
#else
void func_800E20C4_ovl1(u8 *);
#endif
void func_800F28CC_ovl1(Gfx **);
#ifndef TARGET_PC /* on PC, declared above */
void func_80107368_ovl2(Gfx **, s32, s32, s32);
void func_80108038_ovl2(Gfx **, s32, u8 *, u8 *);
#endif
void func_80108494_ovl2(Gfx **, s32, s32, s32);
u8 *func_8010CB24_ovl2(s32);
u8 *func_8010CBA0_ovl2(u8 *);
extern s32 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern s32 D_800F295C;
extern s32 D_801056A0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8010581C (a MenuPageSlot *) */
extern Pg *D_8010581C;
#endif
extern s32 D_80106260;
#ifndef TARGET_PC /* on PC, D_80106263 is read as the low byte of D_80106260 */
extern u8 D_80106263;
#endif
extern s32 D_80106370;
extern s32 D_80106614;
#ifdef TARGET_PC
/* PC: these two names are fields of overlay 2's scene node D_80133AA0 (port_decls.h, port.h's SceneNode): its display
 * list (+0x10) and its first matrix (+0x1C). */
#define D_80133AB0 (D_80133AA0.dl)
#define D_80133ABC (D_80133AA0.local)
#else
extern Gfx *D_80133AB0;
extern u8 D_80133ABC[];
#endif
extern s32 D_8015CD14;
extern s32 D_8015CD4C[2];
#ifndef TARGET_PC /* on PC, port_decls.h declares the display lists D_800F36C8 and D_800F3780 */
extern u8 D_F36C8[];
extern u8 D_F3780[];
#endif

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
#ifdef TARGET_PC
/* PC: the page slots D_8010581C are MenuPageSlots (port_decls.h), which the N64 file reads through its view Pg (unk0
 * the page, unk4 the alpha, unk6 the flags, unk8 asked); a command that calls a display list holds the list's address
 * whole (port.h); the texts go to func_80108038_ovl2 as keys (MenuKey), 0 for no second text, as the N64's NULL. */
void func_801075DC_ovl2(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *g = *arg0;
    MenuPageSlot *slot;
    s32 i;
    u8 *a;
    s32 fade;
    MenuKey name;
    MenuKey secondName;

    D_80133AB0 = g;
    func_800E20C4_ovl1(D_80133ABC);
    fade = arg1;
    if (fade >= 0x100) {
        fade = 0xFF;
    }
    port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call the list D_800F36C8 */
    if (D_8015CD4C[0] >= 0) {
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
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
    for (i = 0, slot = D_8010581C; i < 0x60; i++, slot++) {
        if (slot->page != NULL) {
            if (slot->alpha > 0) {
                if (slot->asked == 0 && (slot->flags & 8)) {
                    slot->alpha = 0;
                }
                func_80107368_ovl2(&g, slot->page, slot->alpha, slot->flags);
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
    if (D_80106260 & 0xFF) {
        /* PC: the N64 reads the byte D_80106263, the last of D_80106260 in its memory: the low 8 bits. */
        s32 nameMode = D_80106260 & 0xFF;
        i = D_80106260 >> 8;
        port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call the list D_800F36C8 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        if ((D_80097EC0 & 0x80000) && (((D_80097EC0 & 0x1000) && arg2 == 2) || ((D_80097EC0 & 0x28000) && arg2 == 3))) {
            name = menu_key_text(func_8010CB24_ovl2(i));
            func_80108038_ovl2(&g, nameMode | 0x200, name, 0);
        } else if ((D_800A957C & 1) && D_80106370 == -1) {
            a = func_8010CB24_ovl2(i);
            name = menu_key_text(a);
            secondName = menu_key_text(func_8010CBA0_ovl2(func_8010CB24_ovl2(i + 2)));
            func_80108038_ovl2(&g, nameMode | 0x100, name, secondName);
        } else {
            name = menu_key_text(func_8010CB24_ovl2(i));
            func_80108038_ovl2(&g, nameMode, name, 0);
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
#else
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
#endif
