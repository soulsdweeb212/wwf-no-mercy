#include "common.h"

#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (port.h), which the N64 version keeps in an s32; the records of D_8015C908 are
 * port_decls.h's ScenePicture, and func_80116F40_ovl2 builds the display list of one. */
void func_80116F40_ovl2(Gfx **, ScenePicture *);

void func_80117830_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;
    s32 i;

    for (i = 0; i < 4; i++) {
        func_80116F40_ovl2(&g, &D_8015C908[i]);
    }
    *arg0 = g;
}
#else
typedef struct {
    u8 pad0[0xF0];
} Unk8015C908;

void func_80116F40_ovl2(s32 *, Unk8015C908 *);
extern Unk8015C908 D_8015C908[4];

/* func_80117830_ovl2 - name: buildPictureLists(gfx)
 *
 * Builds the display lists of the four scene pictures of D_8015C908 (func_80116F40_ovl2).
 */
void func_80117830_ovl2(s32 *arg0) {
    s32 g = *arg0;
    s32 i;

    for (i = 0; i < 4; i++) {
        func_80116F40_ovl2(&g, &D_8015C908[i]);
    }
    *arg0 = g;
}
#endif
