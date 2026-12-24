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

/* func_8011846C_ovl3 - name: drawModeBanner(gfx, screen)
 *
 * Draws two pictures of the banner at the top of a menu screen with func_8011851C_ovl3: for screens 2 to 4 the
 * pictures (screen - 1, 0, 0); for any other screen the three bytes of D_8014A5B8's row for the game mode
 * (func_801091F0_ovl3), row 8 when that is 0xC.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *
 * Worth knowing:
 *   - func_801091F0_ovl3 returns an s8 (D_800A9478 +0x100); this file declares it as returning an s32.
 *   - That the row is the game mode is inferred from func_801091F0_ovl3's other callers.
 */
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
