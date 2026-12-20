#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifndef TARGET_PC /* on PC, a shape is port_decls.h's SceneModelShape */
typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
} Model;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011C03C_ovl2, and D_80131930 is row 9 of D_801318A0 */
s32 func_8011C03C_ovl2(Gfx **, Model *, s32);
extern Model D_80131930;
#else
#define D_80131930 D_801318A0[9]
#endif

/* func_8011C32C_ovl2 - name: drawModel80131930(gfx)
 *
 * The same for the model D_80131930 at frame 0.
 */
#ifdef TARGET_PC
/* PC: the shape D_80131930 is row 9 of D_801318A0 (port_decls.h's SceneModelShape); its display list and vertices go
 * into the commands through port_dl_write_addr, as in func_8011C274_ovl2. */
void func_8011C32C_ovl2(Gfx **gfx) {
    Gfx *g = *gfx;
    u32 loadVertices = _SHIFTL(0x01, 24, 8) | _SHIFTL(D_80131930.vtxCount, 12, 8) | _SHIFTL(D_80131930.vtxCount, 1, 7);

    port_dl_write_addr(g++, 0xDE000000, D_80131930.dl); /* DL: call the shape's list */
    port_dl_write_addr(g++, loadVertices, D_80131930.vtx); /* VTX: the shape's vertices, slots 0 on */
    if (func_8011C03C_ovl2(&g, &D_80131930, 0) != 0) {
        GW(g++, 0x07000206, 0x604);
    }
    *gfx = g;
}
#else
void func_8011C32C_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;

    GW(g++, 0xDE000000, D_80131930.unk0);
    GW(g++, _SHIFTL(0x01, 24, 8) | _SHIFTL(D_80131930.unk8, 12, 8) | _SHIFTL(D_80131930.unk8, 1, 7), D_80131930.unk4);
    if (func_8011C03C_ovl2(&g, &D_80131930, 0) != 0) {
        GW(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
#endif
