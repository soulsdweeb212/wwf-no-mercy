#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} Tex;

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's ScenePicture, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_PICTURE_PC_OFFSET(0xE4)];
#else
    u8 pad0[0xE4];
#endif
    u16 unkE4;
    s16 unkE6;
    u8 padE8[4];
    s16 unkEC;
} Unk80111CCC;
#ifdef TARGET_PC /* PC: the view's fields lie where ScenePicture has them */
_Static_assert(offsetof(Unk80111CCC, unkE4) == offsetof(ScenePicture, unkE4) &&
                   offsetof(Unk80111CCC, unkE6) == offsetof(ScenePicture, unkE6) &&
                   offsetof(Unk80111CCC, unkEC) == offsetof(ScenePicture, unkEC),
               "Unk80111CCC is this file's view of ScenePicture");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DB2A4_ovl1 and func_800F068C_ovl1 */
void func_800DB2A4_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
Tex *func_800F068C_ovl1(s32, s32 *, u8 **);
#endif

/* func_80111CCC_ovl2 - name: drawSpinningPicture(gfx, picture)
 *
 * Draws picture +0xEC of overlay 1's set of 60 (func_800F068C_ovl1) rotated and scaled at the centre of the screen
 * (func_800DB2A4_ovl1), its palette loaded first. +0xE4 is the size, +0xE6 squeezes it.
 *
 * Worth knowing:
 *   - func_800F068C_ovl1 is defined to return nothing and to take its out-parameters as s32s; the N64 caller reads
 *     the picture it leaves in v0.
 */
#ifdef TARGET_PC
/* PC: func_800F068C_ovl1 gives the frame's picture as a MenuPicture (the N64 file's view Tex: unk4 the width, unk6 the
 * height) and its texels and palette as pointers, which the N64 keeps in an s32 and a u8 *; on the N64 it is defined
 * void and leaves the picture in v0 (port_decls.h). The palette goes into its command by its address (port.h), where
 * the N64 writes its physical one. */
void func_80111CCC_ovl2(Gfx **arg0, Unk80111CCC *arg1) {
    u8 *texels;
    u16 *palette;
    Gfx *g = *arg0;
    MenuPicture *picture;
    s32 w;
    s32 h;

    GW(g++, 0xE3000C00, 0x80000);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0);
    if (arg1->unkE6 != 0) {
        w = (arg1->unkE4 + arg1->unkE4 * arg1->unkE6) * 0x1E0 / 320;
        h = arg1->unkE4 * (8 - arg1->unkE6) / 8;
    } else {
        w = arg1->unkE4 * 0x1E0 / 320;
        h = arg1->unkE4;
    }
    picture = func_800F068C_ovl1(arg1->unkEC, &texels, &palette);
    if (picture != NULL) {
        port_dl_write_addr(g++, 0xFD100000, palette); /* SETTIMG: the palette, RGBA 16-bit */
        GW(g++, 0xE8000000, 0);
        GW(g++, 0xF5000100, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF0000000, 0x0703C000);
        GW(g++, 0xE7000000, 0);
        func_800DB2A4_ovl1(&g, texels, 0, 0xF0, 0x78, picture->width, picture->height, w, h, picture->width, 0);
    }
    *arg0 = g;
}
#else
void func_80111CCC_ovl2(Gfx **arg0, Unk80111CCC *arg1) {
    s32 tex;
    u8 *pal;
    Gfx *g = *arg0;
    Tex *p;
    s32 w;
    s32 h;

    GW(g++, 0xE3000C00, 0x80000);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0);
    if (arg1->unkE6 != 0) {
        w = (arg1->unkE4 + arg1->unkE4 * arg1->unkE6) * 0x1E0 / 320;
        h = arg1->unkE4 * (8 - arg1->unkE6) / 8;
    } else {
        w = arg1->unkE4 * 0x1E0 / 320;
        h = arg1->unkE4;
    }
    p = func_800F068C_ovl1(arg1->unkEC, &tex, &pal);
    if (p != NULL) {
        GW(g++, 0xFD100000, pal - 0x80000000);
        GW(g++, 0xE8000000, 0);
        GW(g++, 0xF5000100, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF0000000, 0x0703C000);
        GW(g++, 0xE7000000, 0);
        func_800DB2A4_ovl1(&g, tex, 0, 0xF0, 0x78, p->unk4, p->unk6, w, h, p->unk4, 0);
    }
    *arg0 = g;
}
#endif
