#include "common.h"

typedef struct Vtx {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    char pad6[2];
    s16 unk8;
    s16 unkA;
} Vtx;

/* func_8011BF68_ovl3 - name: setVertex(vertex, x, y, s, t)
 *
 * Sets one of the menus' vertices: x, y, z 0, and texture coordinates s and t in whole texels (stored << 5, the
 * vertex's 10.5 fixed point). Its colour is left as it is.
 */
#ifdef TARGET_PC
/* PC: the vertex comes as void *, as port_decls.h declares it: each caller has a view of its own of the menus' 16-byte
 * vertices. */
void func_8011BF68_ovl3(void *vertex, s16 x, s16 y, s32 s, s32 t) {
    Vtx *vtx = vertex;

    vtx->unk0 = x;
    vtx->unk2 = y;
    vtx->unk4 = 0;
    vtx->unk8 = s << 5;
    vtx->unkA = t << 5;
}
#else
void func_8011BF68_ovl3(Vtx *vtx, s16 arg1, s16 arg2, s32 arg3, s32 arg4) {
    vtx->unk0 = arg1;
    vtx->unk2 = arg2;
    vtx->unk4 = 0;
    vtx->unk8 = arg3 << 5;
    vtx->unkA = arg4 << 5;
}
#endif
