#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: what func_800DF3BC_ovl1 gives for a text is port_decls.h's TextSlot: unk4 is its image, unkC its pitch, unkE its
 * height and unk10 its width. */
typedef TextSlot Img;
#else
typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;
#endif

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's ScenePicture, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xE4)];
#else
    u8 pad0[0xE4];
#endif
    u16 unkE4;
    u8 padE6[6];
    s16 unkEC;
} Unk80112454;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk80112454, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk80112454, unkEC) == offsetof(ScenePicture, unkEC),
               "Unk80112454 is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Img *func_800DF3BC_ovl1(s8 *, s32);
#endif
s8 *func_80112308_ovl2(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares the lists by their own addresses, D_800F3748 and D_800F3780 */
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80112454_ovl2 - name: drawCenteredText(gfx, picture)
 *
 * Draws the text func_80112308_ovl2 gives for +0xEC, centred on the screen and scaled by +0xE4 (0x100: its own size),
 * with func_800DB9E8_ovl1.
 */
void func_80112454_ovl2(Gfx **arg0, Unk80112454 *arg1) {
    Gfx *g = *arg0;
#ifdef TARGET_PC
    /* PC: overlay 1 is asked for the text by its key (menu_key_text, port_decls.h), where the N64 passes its address. */
    s8 *text = func_80112308_ovl2(arg1->unkEC);
    Img *p = func_800DF3BC_ovl1(menu_key_text(text), 0x8104);
#else
    Img *p = func_800DF3BC_ovl1(func_80112308_ovl2(arg1->unkEC), 0x8104);
#endif
    s32 w;
    s32 h;

    if (p != NULL) {
#ifdef TARGET_PC
        /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
#endif
        GW(g++, 0xFA000000, 0xFF);
        GW(g++, 0xFB000000, 0);
        func_8000A3B8(&g);
#ifdef TARGET_PC
        /* PC: the text's fields by their TextSlot names. */
        w = p->width * 0x1E0 / 320 * arg1->unkE4 / 256;
        h = p->height * arg1->unkE4 / 256;
        func_800DB9E8_ovl1(&g, p->image, 0, (0x1E0 - w) / 2, (0xF0 - h) / 2, p->width, p->height, w, h, p->pitch);
#else
        w = p->unk10 * 0x1E0 / 320 * arg1->unkE4 / 256;
        h = p->unkE * arg1->unkE4 / 256;
        func_800DB9E8_ovl1(&g, p->unk4, 0, (0x1E0 - w) / 2, (0xF0 - h) / 2, p->unk10, p->unkE, w, h, p->unkC);
#endif
    }
    *arg0 = g;
}
