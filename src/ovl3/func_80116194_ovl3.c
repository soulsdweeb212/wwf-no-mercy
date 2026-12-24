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

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Pic;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
} S800BD4D0;

#ifdef TARGET_PC
/* PC: D_800BD4D0 is 0xD0 bytes; the byte at its +0xD0 is the variable D_800BD5A0 (as the developer boot's table). */
extern u8 D_800BD5A0;
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern Pic *D_801497FC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares the lists D_800F3748, D_800F3780, D_8014A568 and func_800E06D8_ovl1 */
extern u8 D_F3748[];
extern u8 D_F3780[];
extern u8 D_14A568[];

Tex *func_800E06D8_ovl1(Gfx **, s32);
#endif
void func_800DB0D0_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_80116194_ovl3 - name: drawCardPictures(gfx, y, alpha)
 *
 * Draws the pictures of the card D_801497FC[D_800BD4D0 +0xD0] at height y: rows of {id, x, y, width, height} up to an
 * id of 0; a negative id draws a dark box (overlay 3's list at 0x8014A568, named D_14A568, at half alpha), any other
 * its picture. Returns
 * the end row's second number (inferred: the x where the names go).
 */
s32 func_80116194_ovl3(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *dl = *arg0;
#ifdef TARGET_PC
    /* PC: D_800BD5A0 (see above) */
    s32 n = D_800BD5A0;
#else
    s32 n = D_800BD4D0.unkD0;
#endif
    Gfx *g = dl; /* g is in memory; the load of n stands between its first value and its store */
    Pic *e;
    s32 alpha;
    Tex *tex;

#ifdef TARGET_PC
    /* PC: the lists' addresses through port.h's port_dl_write_addr; the N64 writes their physical addresses. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call overlay 1's list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call overlay 1's list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
#endif
    alpha = 0;
    e = D_801497FC[n];
    while (e->unk0 != 0) {
        if (e->unk0 < 0) {
            if (alpha != 0x80) {
                alpha = 0x80;
                GW(g++, 0xFA000000, (arg2 / 2) & 0xFF);
            }
            GW(g++, 0x02180000, VXY(e->unk2, arg1 + e->unk4));
            GW(g++, 0x02180002, VXY(e->unk6, arg1 + e->unk4));
            GW(g++, 0x02180004, VXY(e->unk2, arg1 + e->unk8));
            GW(g++, 0x02180006, VXY(e->unk6, arg1 + e->unk8));
#ifdef TARGET_PC
            /* PC: the list's address through port.h's port_dl_write_addr, as above. */
            port_dl_write_addr(g++, 0xDE000000, D_8014A568); /* DL: call overlay 3's list D_8014A568 */
#else
            GW(g++, 0xDE000000, D_14A568);
#endif
        } else {
            if (alpha != 0xFF) {
                alpha = 0xFF;
                GW(g++, 0xFA000000, arg2 & 0xFF);
                GW(g++, 0xFC5196A3, 0x112CFE7F);
            }
            tex = func_800E06D8_ovl1(&g, e->unk0);
            if (tex != NULL) {
                s32 w = e->unk6 / 2;
#ifdef TARGET_PC
                /* PC: the picture's size by its MenuPicture names. */
                func_800DB0D0_ovl1(&g, 0, e->unk2 - w, arg1 + e->unk4, e->unk2 + w, arg1 + e->unk4 + e->unk8, 0, 0, tex->width, tex->height);
#else
                func_800DB0D0_ovl1(&g, 0, e->unk2 - w, arg1 + e->unk4, e->unk2 + w, arg1 + e->unk4 + e->unk8, 0, 0, tex->unk4, tex->unk6);
#endif
            }
        }
        e++;
    }
    if (alpha != 0xFF) {
        GW(g++, 0xFA000000, arg2 & 0xFF);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
    }
    *arg0 = g;
    return e->unk2;
}
