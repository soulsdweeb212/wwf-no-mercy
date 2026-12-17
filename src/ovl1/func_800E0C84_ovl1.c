#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1 */
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);
#endif

/* func_800E0C84_ovl1 - name: loadPicturePalette(gfx, key)
 *
 * Writes, at *gfx, the commands that load the picture key's palette (256 colours for 8 bits a texel, 16 for 4) and
 * returns the address of its texels; 0 when the picture is not loaded yet.
 */
#ifdef TARGET_PC
/* PC: the palette and the texels are pointers (s32 on the N64), the palette's address goes into SETTIMG whole, and
 * the result is the texels' address, which the N64 returns in an s32. */
u8 *func_800E0C84_ovl1(Gfx **arg0, MenuKey key) {
    Gfx *g = *arg0;
    u8 *texels;
    u16 *palette;
    MenuPicture *picture = func_800E0680_ovl1(key, &texels, &palette);

    if (picture == NULL) {
        return NULL;
    }
    if (picture->bitsPerTexel == 8) {
        port_dl_write_addr(g++, 0xFD100000, palette); /* SETTIMG: the palette, RGBA 16-bit */
        GW(g++, 0xE8000000, 0);                /* TILESYNC */
        GW(g++, 0xF5000100, 0x07000000);       /* SETTILE: tile 7 at TMEM 0x100, where the palette goes */
        GW(g++, 0xE6000000, 0);                /* LOADSYNC */
        GW(g++, 0xF0000000, 0x073FC000);       /* LOADTLUT: tile 7, 256 colours */
        GW(g++, 0xE7000000, 0);                /* PIPESYNC */
    } else {
        port_dl_write_addr(g++, 0xFD100000, palette); /* SETTIMG: the palette, RGBA 16-bit */
        GW(g++, 0xE8000000, 0);                /* TILESYNC */
        GW(g++, 0xF5000100, 0x07000000);       /* SETTILE: tile 7 at TMEM 0x100, where the palette goes */
        GW(g++, 0xE6000000, 0);                /* LOADSYNC */
        GW(g++, 0xF0000000, 0x0703C000);       /* LOADTLUT: tile 7, 16 colours */
        GW(g++, 0xE7000000, 0);                /* PIPESYNC */
    }
    *arg0 = g;
    return texels;
}
#else
s32 func_800E0C84_ovl1(Gfx **arg0, s32 arg1) {
    Gfx *g = *arg0;
    s32 x;
    s32 y;
    Tex *t = func_800E0680_ovl1(arg1, &x, &y);

    if (t == NULL) {
        return 0;
    }
    if (t->unk8 == 8) {
        GW(g++, 0xFD100000, y - 0x80000000);
        GW(g++, 0xE8000000, 0);
        GW(g++, 0xF5000100, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF0000000, 0x073FC000);
        GW(g++, 0xE7000000, 0);
    } else {
        GW(g++, 0xFD100000, y - 0x80000000);
        GW(g++, 0xE8000000, 0);
        GW(g++, 0xF5000100, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF0000000, 0x0703C000);
        GW(g++, 0xE7000000, 0);
    }
    *arg0 = g;
    return x;
}
#endif
