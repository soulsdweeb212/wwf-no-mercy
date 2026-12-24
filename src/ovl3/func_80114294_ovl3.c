#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

#ifdef TARGET_PC
/* PC: the picture's header is port_decls.h's MenuPicture (width at +4, height at +6). */
typedef MenuPicture Tex;
#else
typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
} Tex;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 and overlay 1's lists D_800F3748 and D_800F3780 */
Tex *func_800E06D8_ovl1(Gfx **, s32);
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_80114294_ovl3 - name: drawPictureRect(gfx, id, x0, y0, x1, y1, alpha)
 *
 * Draws picture id (func_800E06D8_ovl1 loads it) stretched over (x0, y0) to (x1, y1) at alpha, with overlay 1's lists
 * at 0x800F3780 and 0x800F3748 (the C names them by their physical addresses, D_F3780 and D_F3748) and its four
 * vertices; picture 0x45A0 also gets the colour 0x270055 (inferred: a tint).
 */
void func_80114294_ovl3(Gfx **arg0, u16 id, s32 x0, s32 y0, s32 x1, s32 y1, u8 alpha) {
    Gfx *g = *arg0;
    Tex *tex;

#ifdef TARGET_PC
    /* PC: the lists' addresses through port.h's port_dl_write_addr; the N64 writes their physical addresses. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call overlay 1's list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call overlay 1's list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
#endif
    GW(g++, 0xFB000000, 0xFF);
    if ((id) == 0x45A0) {
        GW(g++, 0xFA000000, alpha | 0x27005500);
    } else {
        GW(g++, 0xFA000000, alpha);
    }
    GW(g++, 0xE200001C, 0x504240);
    tex = func_800E06D8_ovl1(&g, id);
    if (tex != NULL) {
        GW(g++, 0x02180000, VXY(x0, y0));
        GW(g++, 0x02180002, VXY(x1, y0));
        GW(g++, 0x02180004, VXY(x0, y1));
        GW(g++, 0x02180006, VXY(x1, y1));
        GW(g++, 0x02140000, 0);
#ifdef TARGET_PC
        /* PC: the picture's size by its MenuPicture names. */
        GW(g++, 0x02140002, tex->width << 21);
        GW(g++, 0x02140004, (u32)(tex->height << 21) >> 16);
        GW(g++, 0x02140006, ((u32)(tex->height << 21) >> 16) | (tex->width << 21));
#else
        GW(g++, 0x02140002, tex->unk4 << 21);
        GW(g++, 0x02140004, (u32)(tex->unk6 << 21) >> 16);
        GW(g++, 0x02140006, ((u32)(tex->unk6 << 21) >> 16) | (tex->unk4 << 21));
#endif
        GW(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
