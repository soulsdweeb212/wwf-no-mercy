#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DE14C_ovl1(Gfx **, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0680_ovl1 and D_800F3748; func_801085AC_ovl2: below */
s32 func_800E0680_ovl1(s32, s32 *, s32 *);
void func_801085AC_ovl2(Gfx **, s32, s32, s32);
extern u8 D_F3748[];
#endif

/* func_80108494_ovl2 - name: drawBackgroundPair(gfx, topPicture, underPicture, topAlpha)
 *
 * Draws the background (func_801085AC_ovl2): when topAlpha is below 0xFF, underPicture first at full alpha, then
 * topPicture over it at topAlpha (inferred: a cross-fade); otherwise topPicture alone. When neither picture is
 * found it fades the screen to black (func_800DE14C_ovl1, -0x100).
 *
 * Worth knowing:
 *   - func_800E0680_ovl1 gives each picture's header, texels and palette; the N64 keeps the two addresses in an s32[2].
 */
#ifdef TARGET_PC
/* PC: func_800E0680_ovl1 gives the picture as a MenuPicture and its texels and palette as pointers, which the N64
 * keeps in two s32s; func_801085AC_ovl2 takes them with the types of its PC definition. The first command holds the
 * list's address whole (port.h). */
void func_801085AC_ovl2(Gfx **gfx, MenuPicture *picture, u8 *texels, u16 *palette);

void func_80108494_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *texels;
    u16 *palette;
    Gfx *g = *arg0;
    s32 drawn = 0;
    MenuPicture *picture;

    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
    GW(g++, 0xFA000000, 0xFF);
    picture = func_800E0680_ovl1(arg2, &texels, &palette);
    if (picture != NULL) {
        if (arg3 < 0xFF) {
            func_801085AC_ovl2(&g, picture, texels, palette);
            drawn = 1;
            GW(g++, 0xFA000000, arg3 & 0xFF);
        }
    }
    picture = func_800E0680_ovl1(arg1, &texels, &palette);
    if (picture != NULL) {
        func_801085AC_ovl2(&g, picture, texels, palette);
        drawn = 1;
    }
    if (drawn == 0) {
        func_800DE14C_ovl1(&g, -0x100);
    }
    *arg0 = g;
}
#else
void func_80108494_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 size[2];
    Gfx *g = *arg0;
    s32 drawn = 0;
    s32 tex;

    GW(g++, 0xDE000000, D_F3748);
    GW(g++, 0xFA000000, 0xFF);
    tex = func_800E0680_ovl1(arg2, &size[0], &size[1]);
    if (tex != 0) {
        if (arg3 < 0xFF) {
            func_801085AC_ovl2(&g, tex, size[0], size[1]);
            drawn = 1;
            GW(g++, 0xFA000000, arg3 & 0xFF);
        }
    }
    tex = func_800E0680_ovl1(arg1, &size[0], &size[1]);
    if (tex != 0) {
        func_801085AC_ovl2(&g, tex, size[0], size[1]);
        drawn = 1;
    }
    if (drawn == 0) {
        func_800DE14C_ovl1(&g, -0x100);
    }
    *arg0 = g;
}
#endif
