#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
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

void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifdef TARGET_PC
/* PC: func_800F0DB8_ovl1 takes the text as a MenuKey and returns the drawn text's TextSlot, as its PC definition does.
 * port_decls.h declares the palette D_801031B4, which the N64 names by its physical address D_1031B4. */
TextSlot *func_800F0DB8_ovl1(MenuKey text);
#else
Img *func_800F0DB8_ovl1(s32);
extern u8 D_1031B4[];
#endif

/* func_800F0EA0_ovl1 - name: drawFontTextAt(gfx, text, x, y, scale, flags)
 *
 * Draws text in overlay 1's font (makeFontText) at (x, y), scaled by scale / 256, aligned by flags (0x800 centred,
 * 0x100 right; 0x400 middle, 0x200 bottom), with palette D_1031B4. A text 0x180 or more wide is drawn 0x180 wide
 * from x = 0x30 instead, not aligned across.
 *
 * Worth knowing:
 *   - Nothing is drawn for text 0 or when the text cannot be made.
 */
#ifdef TARGET_PC
/* PC: text is a MenuKey, an s32 on the N64: the text's address, or a number with bit 30 set (func_800F0DB8_ovl1).
 * The drawn text is read through the shared TextSlot, which the N64 file reads through its view Img (unkC pitch, unkE
 * height, unk10 width). */
void func_800F0EA0_ovl1(Gfx **gfx, MenuKey text, s32 x, s32 y, s32 scale, s32 flags) {
    Gfx *g = *gfx;
    TextSlot *slot;
    s32 w;
    s32 h;

    if (text != 0) {
        slot = func_800F0DB8_ovl1(text);
        if (slot != NULL) {
            w = slot->width * scale / 256;
            h = slot->height * scale / 256;
            if (w >= 0x180) {
                x = 0x30;
                w = 0x180;
            } else if (flags & 0x800) {
                x -= w / 2;
            } else if (flags & 0x100) {
                x -= w;
            }
            if (flags & 0x400) {
                y -= h / 2;
            } else if (flags & 0x200) {
                y -= h;
            }
            GW(g++, 0xFC5196A3, 0x112CFE7F);
            port_dl_write_addr(g++, 0xFD100000, D_801031B4); /* SETTIMG: the palette, RGBA 16-bit */
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x0703C000);
            GW(g++, 0xE7000000, 0);
            if ((w >= 0x180) | (scale != 0x100)) {
                GW(g++, 0xE3000C00, 0x80000);
                func_800DB9E8_ovl1(&g, slot->image, 0, x, y, slot->width, slot->height, w, h, slot->pitch);
            } else {
                GW(g++, 0xE3000C00, 0);
                func_800DACD8_ovl1(&g, slot->image, 0, x, y, slot->pitch, slot->height, slot->width, slot->height);
            }
            *gfx = g;
        }
    }
}
#else
void func_800F0EA0_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Gfx *g = *arg0;
    Img *p;
    s32 w;
    s32 h;

    if (arg1 != 0) {
        p = func_800F0DB8_ovl1(arg1);
        if (p != NULL) {
            w = p->unk10 * arg4 / 256;
            h = p->unkE * arg4 / 256;
            if (w >= 0x180) {
                arg2 = 0x30;
                w = 0x180;
            } else if (arg5 & 0x800) {
                arg2 -= w / 2;
            } else if (arg5 & 0x100) {
                arg2 -= w;
            }
            if (arg5 & 0x400) {
                arg3 -= h / 2;
            } else if (arg5 & 0x200) {
                arg3 -= h;
            }
            GW(g++, 0xFC5196A3, 0x112CFE7F);
            GW(g++, 0xFD100000, D_1031B4);
            GW(g++, 0xE8000000, 0);
            GW(g++, 0xF5000100, 0x07000000);
            GW(g++, 0xE6000000, 0);
            GW(g++, 0xF0000000, 0x0703C000);
            GW(g++, 0xE7000000, 0);
            if ((w >= 0x180) | (arg4 != 0x100)) {
                GW(g++, 0xE3000C00, 0x80000);
                func_800DB9E8_ovl1(&g, p->unk4, 0, arg2, arg3, p->unk10, p->unkE, w, h, p->unkC);
            } else {
                GW(g++, 0xE3000C00, 0);
                func_800DACD8_ovl1(&g, p->unk4, 0, arg2, arg3, p->unkC, p->unkE, p->unk10, p->unkE);
            }
            *arg0 = g;
        }
    }
}
#endif
