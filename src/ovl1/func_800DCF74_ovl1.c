#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct Img {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F3748, D_800F3780 and D_800F37B0 */
extern Gfx D_F3748[];
extern Gfx D_F3780[];
extern Gfx D_F37B0[];
#endif

void func_8000A3B8(Gfx **);
#ifdef TARGET_PC
/* PC: the types of func_800DCD28_ovl1's definition (the image is a pointer there, an s32 here). */
void func_800DCD28_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
#else
void func_800DCD28_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Img *func_800DF3BC_ovl1(s32, s32);
#endif

/* func_800DCF74_ovl1 - name: drawTextWiped(gfx, text, x, y, fade, flags, place)
 *
 * Draws a text uncovered by fade (func_800DCD28_ovl1).
 */
#ifdef TARGET_PC
/* PC: text is a MenuKey and its entry port_decls.h's TextSlot (Img on the N64: image +0x04, an s32 there, pitch
 * +0x0C, height +0x0E, width +0x10, which the N64 reads as s16). The lists' addresses go into the commands whole. */
void func_800DCF74_ovl1(Gfx **arg0, MenuKey text, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    TextSlot *slot;

    slot = func_800DF3BC_ovl1(text, arg5);
    if (slot != NULL) {
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
        func_8000A3B8(&g);
        func_800DCD28_ovl1(&g, slot->image, arg2, arg3, slot->pitch, slot->height, (s16)slot->width, arg4, arg5,
                           arg6);
        port_dl_write_addr(g++, 0xDE000000, D_800F37B0); /* DL: call the list D_800F37B0 */
        *arg0 = g;
    }
}
#else
void func_800DCF74_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    Img *img;

    img = func_800DF3BC_ovl1(arg1, arg5);
    if (img != NULL) {
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
        func_8000A3B8(&g);
        func_800DCD28_ovl1(&g, img->unk4, arg2, arg3, img->unkC, img->unkE, img->unk10, arg4, arg5, arg6);
        GW(g++, 0xDE000000, D_F37B0);
        *arg0 = g;
    }
}
#endif
