#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern u16 D_80148168[];

void func_800DABC0_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 and func_8011C5D4_ovl3 */
Tex *func_800E06D8_ovl1(Gfx **, s32);
void func_8011C5D4_ovl3(Gfx **, s32, Tex *, Range *, Range *, s32, s32);
#endif

/* func_80122BF8_ovl3 - name: drawPartFrame(gfx, box, index, frame)
 *
 * Draws the frame picture of row index of D_80148168 (two u16 a row: a picture id and a character) over the box's
 * first two corners, through func_8011C5D4_ovl3; with no picture, an untextured box in the colour that the combine
 * mode 0xFC51FEA3 gives (inferred). Returns the picture id (0 for none).
 *
 * Terms:
 *   frame   the menus' frame count, for func_800DABC0_ovl1 (inferred).
 */
#ifdef TARGET_PC
/* PC: the box is a pointer (an s32 on the N64), and the picture's header is a MenuPicture (port_decls.h). */
s32 func_80122BF8_ovl3(Gfx **gfx, MenuPoint *box, s32 index, s32 frame) {
    Range x;
    Range y;
    Gfx *g;
    s32 row;
    MenuPicture *picture;

    g = *gfx;
    func_800DABC0_ovl1(frame, &x, &y);
    row = (index & 0xFF) * 2;
    if (D_80148168[row] != 0) {
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        picture = func_800E06D8_ovl1(&g, D_80148168[row]);
        func_8011C5D4_ovl3(&g, box, picture, &x, &y, 2, 0);
    } else {
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        func_8011C5D4_ovl3(&g, box, NULL, &x, &y, 2, 0);
    }
    GW(g++, 0x07000206, 0x604);
    if (D_80148168[row] == 0) {
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
    }
    *gfx = g;
    return D_80148168[row];
}
#else
s32 func_80122BF8_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    Gfx *g;
    s32 n;

    g = *arg0;
    func_800DABC0_ovl1(arg3, &x, &y);
    n = (arg2 & 0xFF) * 2;
    if (D_80148168[n] != 0) {
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        func_8011C5D4_ovl3(&g, arg1, func_800E06D8_ovl1(&g, D_80148168[n]), &x, &y, 2, 0);
    } else {
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        func_8011C5D4_ovl3(&g, arg1, NULL, &x, &y, 2, 0);
    }
    GW(g++, 0x07000206, 0x604);
    if (D_80148168[n] == 0) {
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
    }
    *arg0 = g;
    return D_80148168[n];
}
#endif
