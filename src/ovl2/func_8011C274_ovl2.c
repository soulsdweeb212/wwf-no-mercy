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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011C03C_ovl2 */
s32 func_8011C03C_ovl2(Gfx **, Model *, s32);
#endif

/* func_8011C274_ovl2 - name: drawModel(gfx, frame, model)
 *
 * Calls the model's display list, loads its vertices, and when frame is below 0x1C and its texture loads, draws two
 * triangles.
 */
#ifdef TARGET_PC
/* PC: the shape is port_decls.h's SceneModelShape, whose display list and vertices are PC addresses: they go into the
 * commands through port_dl_write_addr, where the N64 writes the 32-bit words of its own view of the row. */
void func_8011C274_ovl2(Gfx **gfx, u32 frame, SceneModelShape *shape) {
    Gfx *g = *gfx;
    u32 loadVertices = _SHIFTL(0x01, 24, 8) | _SHIFTL(shape->vtxCount, 12, 8) | _SHIFTL(shape->vtxCount, 1, 7);

    port_dl_write_addr(g++, 0xDE000000, shape->dl); /* DL: call the shape's list */
    port_dl_write_addr(g++, loadVertices, shape->vtx); /* VTX: the shape's vertices, slots 0 on */
    if (frame < 0x1C && func_8011C03C_ovl2(&g, shape, frame) != 0) {
        GW(g++, 0x07000206, 0x604);
    }
    *gfx = g;
}
#else
void func_8011C274_ovl2(Gfx **arg0, u32 arg1, Model *arg2) {
    Gfx *g = *arg0;

    GW(g++, 0xDE000000, arg2->unk0);
    GW(g++, _SHIFTL(0x01, 24, 8) | _SHIFTL(arg2->unk8, 12, 8) | _SHIFTL(arg2->unk8, 1, 7), arg2->unk4);
    if (arg1 < 0x1C && func_8011C03C_ovl2(&g, arg2, arg1) != 0) {
        GW(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
#endif
