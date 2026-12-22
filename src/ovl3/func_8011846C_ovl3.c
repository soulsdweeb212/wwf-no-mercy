#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
} Gfx;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (an s8) */
s32 func_801091F0_ovl3(void);
#endif
void func_8011851C_ovl3(Gfx **, s8, s8, s8);
extern s8 D_8014A5B8[][3];

void func_8011846C_ovl3(Gfx **arg0, s32 arg1) {
    Gfx *dl = *arg0;
    s8 *p;

    switch (arg1) {
    case 2:
    case 3:
    case 4:
        func_8011851C_ovl3(&dl, arg1 - 1, 0, 0);
        break;
    default:
        if (func_801091F0_ovl3() == 0xC) {
            p = D_8014A5B8[8];
        } else {
            p = D_8014A5B8[func_801091F0_ovl3()];
        }
        func_8011851C_ovl3(&dl, p[0], p[1], p[2]);
        break;
    }
    *arg0 = dl;
}
