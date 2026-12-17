#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1, D_800F3748, D_800F3780 and D_800F37B0 */
Img *func_800DF3BC_ovl1(s32, s32);
extern u8 D_F3748[];
extern u8 D_F3780[];
extern u8 D_F37B0[];
#endif

/* func_800DC8B8_ovl1 - name: drawTextScaled(gfx, text, x, y, scale, flags, place)
 *
 * Draws a text centred on x, y at scale / 255 of its size (its own size with place 0x20), stretched across by
 * 480 / 320 when flags has 0x8000 and doubled with place 0x10, at most 0x195 wide.
 */
#ifdef TARGET_PC
/* PC: text is a MenuKey and its entry port_decls.h's TextSlot (Img on the N64: image +0x04, pitch +0x0C, height
 * +0x0E, width +0x10, which the N64 reads as s16). The lists' addresses go into the commands whole. */
void func_800DC8B8_ovl1(Gfx **arg0, MenuKey text, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    TextSlot *slot = func_800DF3BC_ovl1(text, arg5);
    s32 w;
    s32 h;
    s32 dw;
    s32 dh;

    if (slot != NULL) {
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
        func_8000A3B8(&g);
        if (arg5 & 0x8000) {
            w = (s16)slot->width * 480 / 320;
        } else {
            w = (s16)slot->width;
        }
        if (arg6 & 0x10) {
            w *= 2;
            h = slot->height * 2;
        } else {
            h = slot->height;
        }
        if (w >= 0x196) {
            h = h * 0x195 / w;
            w = 0x195;
        }
        if (arg6 & 0x20) {
            dw = w;
            dh = h;
        } else {
            dw = w * arg4 / 255;
            dh = h * arg4 / 255;
        }
        func_800DB9E8_ovl1(&g, slot->image, 0, arg2 - dw / 2, arg3 - dh / 2, (s16)slot->width, slot->height, dw, dh,
                           slot->pitch);
        port_dl_write_addr(g++, 0xDE000000, D_800F37B0); /* DL: call the list D_800F37B0 */
        *arg0 = g;
    }
}
#else
void func_800DC8B8_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    Img *p = func_800DF3BC_ovl1(arg1, arg5);
    s32 w;
    s32 h;
    s32 dw;
    s32 dh;

    if (p != NULL) {
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
        func_8000A3B8(&g);
        if (arg5 & 0x8000) {
            w = p->unk10 * 480 / 320;
        } else {
            w = p->unk10;
        }
        if (arg6 & 0x10) {
            w *= 2;
            h = p->unkE * 2;
        } else {
            h = p->unkE;
        }
        if (w >= 0x196) {
            h = h * 0x195 / w;
            w = 0x195;
        }
        if (arg6 & 0x20) {
            dw = w;
            dh = h;
        } else {
            dw = w * arg4 / 255;
            dh = h * arg4 / 255;
        }
        func_800DB9E8_ovl1(&g, p->unk4, 0, arg2 - dw / 2, arg3 - dh / 2, p->unk10, p->unkE, dw, dh, p->unkC);
        GW(g++, 0xDE000000, D_F37B0);
        *arg0 = g;
    }
}
#endif
