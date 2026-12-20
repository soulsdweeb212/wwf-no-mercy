#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: what func_800DF3BC_ovl1 gives for a text is port_decls.h's TextSlot: unk0 is its text, unk4 its image, unkC its
 * pitch, unkE its height and unk12 its flags. */
typedef TextSlot Img;
#else
typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
} Img;
#endif

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's ScenePicture, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xE6)];
#else
    u8 pad0[0xE6];
#endif
    u16 unkE6;
} Unk801111C0;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk801111C0, unkE6) == offsetof(ScenePicture, unkE6),
               "Unk801111C0 is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: func_80009934 takes the text's address and returns the width of its first characters, as its PC definition does
 * (port_decls.h cannot declare it while files of overlay 3 declare it with other types); the N64 reads that result as
 * a u16 (andi 0xFFFF after the jal). */
u32 func_80009934(u8 *text, u16 flags, s32 count);
#else
u16 func_80009934(s32, u16, s32);
#endif
void func_8000A3B8(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DACD8_ovl1, func_800DF3BC_ovl1 and D_8012E450 (texts) */
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
Img *func_800DF3BC_ovl1(s32, s32);
extern s32 D_8012E450[];
#endif
extern u16 D_8012E46C[];

/* func_801111C0_ovl2 - name: drawCaptionPair(gfx, picture)
 *
 * Draws one or two texts (from the table D_8012E450, picked by bits 12 to 14 of the scene picture's +0xE6) with
 * func_800DACD8_ovl1: the first at (0x20, 0x82), the second at the right edge (0x1C0 - its width, 0x5A). How many
 * lines of the text show grows with the low byte of +0xE6 (func_80009934 gives the height to draw).
 *
 * Terms:
 *   scene picture   one of the four records of D_8015C908: a scene node, then the picture's own fields (its info
 *                   record at +0xDC, its place at +0xE0 and +0xE2, its size at +0xE4, its step at +0xE6).
 *
 * Worth knowing:
 *   - D_8012E450 holds the addresses of seven texts; overlay 1 takes each address as the text's key.
 *   - func_80009934 is defined to return nothing; the N64 caller reads what its last call left in v0 (inferred:
 *     the height of the first n lines).
 */
void func_801111C0_ovl2(Gfx **arg0, Unk801111C0 *arg1) {
    Gfx *g = *arg0;
    Img *p;
    s32 n;
    s32 k;
    s32 k2;

    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0);
    GW(g++, 0xE3000C00, 0);
    func_8000A3B8(&g);
    n = ((arg1->unkE6 & 0xFF) - 10) / 2 + 1;
    k = ((arg1->unkE6 >> 12) & 7) - 1;
    if (k == 1) {
        k2 = 4;
    } else {
        k2 = (k == 5) ? 6 : 0;
    }
#ifdef TARGET_PC
    /* PC: the texts are asked for by their keys (menu_key_text, port_decls.h), where the N64 passes their addresses
     * in s32s; the text's fields are read by their TextSlot names, and its text (a uptr there) is its address. */
    p = func_800DF3BC_ovl1(menu_key_text(D_8012E450[k]), D_8012E46C[k]);
    if (p != NULL) {
        u8 *text = (u8 *)p->text;
        u16 width = func_80009934(text, p->flags, n);
        func_800DACD8_ovl1(&g, p->image, 0, 0x20, 0x82, p->pitch, p->height, width, p->height);
    }
    if (k2 != 0) {
        p = func_800DF3BC_ovl1(menu_key_text(D_8012E450[k2]), D_8012E46C[k2]);
        if (p != NULL) {
            u8 *text = (u8 *)p->text;
            u16 width = func_80009934(text, p->flags, n);
            func_800DACD8_ovl1(&g, p->image, 0, 0x1C0 - p->pitch, 0x5A, p->pitch, p->height, width, p->height);
        }
    }
#else
    p = func_800DF3BC_ovl1(D_8012E450[k], D_8012E46C[k]);
    if (p != NULL) {
        func_800DACD8_ovl1(&g, p->unk4, 0, 0x20, 0x82, p->unkC, p->unkE, func_80009934(p->unk0, p->unk12, n), p->unkE);
    }
    if (k2 != 0) {
        p = func_800DF3BC_ovl1(D_8012E450[k2], D_8012E46C[k2]);
        if (p != NULL) {
            func_800DACD8_ovl1(&g, p->unk4, 0, 0x1C0 - p->unkC, 0x5A, p->unkC, p->unkE, func_80009934(p->unk0, p->unk12, n), p->unkE);
        }
    }
#endif
    *arg0 = g;
}
