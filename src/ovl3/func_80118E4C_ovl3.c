#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif
#ifdef TARGET_PC
/* PC: D_801595B2 is +0xA of menu screen 15 of D_80158360 (port_decls.h's MenuScreen), the one variable there, as
 * overlay 1's func_800EA774_ovl1 reaches it too. */
#define D_801595B2 (D_80158360[15].unkA)
#endif

extern s8 D_80158168;
#ifdef TARGET_PC
/* PC: port_decls.h declares func_801091F0_ovl3 (an s8); the cursor is a Gfx * (pc_rules 3.12), which
 * func_80118F78_ovl3 takes by its address, as its definition does. */
void func_80118F78_ovl3(Gfx **, s32, s32);
#else
extern u16 D_801595B2;
s32 func_801091F0_ovl3(void);
void func_80118F78_ovl3(s32 *, s32, s32);
#endif

/* func_80118E4C_ovl3 - name: drawModeTabs(gfx, selected)
 *
 * Chooses the row of tabs that func_80118F78_ovl3 draws for the game mode (func_801091F0_ovl3): set 0 for modes 0,
 * 4, 5 and 6, set 1 for mode 1, set 3 for mode 7; for mode 3 set 2 when `selected` is 5, 7, 9, 0xC or 0x15 (0x15
 * only when D_80158168 is not 0); for mode 2 set 4 when D_801595B2 is 1 and `selected` is 7, 0xC or 0x15.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *
 * Worth knowing:
 *   - The C copies the cursor into an s32 and passes that word's address to func_80118F78_ovl3, which writes the
 *     cursor back through it.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64 (func_80118F78_ovl3 writes a whole pointer through &g). */
void func_80118E4C_ovl3(Gfx **arg0, s32 arg1) {
    Gfx *g;

    g = *arg0;
    switch (func_801091F0_ovl3()) {
    case 0:
    case 4:
    case 5:
    case 6:
        func_80118F78_ovl3(&g, arg1, 0);
        break;
    case 1:
        func_80118F78_ovl3(&g, arg1, 1);
        break;
    case 7:
        func_80118F78_ovl3(&g, arg1, 3);
        break;
    case 3:
        switch (arg1) {
        case 0x15:
            if (D_80158168 == 0) {
                break;
            }
        case 5:
        case 7:
        case 9:
        case 12:
            func_80118F78_ovl3(&g, arg1, 2);
            break;
        }
        break;
    case 2:
        if (D_801595B2 == 1) {
            switch (arg1) {
            case 7:
            case 12:
            case 0x15:
                func_80118F78_ovl3(&g, arg1, 4);
                break;
            }
        }
        break;
    }
    *arg0 = g;
}
#else
void func_80118E4C_ovl3(s32 *arg0, s32 arg1) {
    s32 g;

    g = *arg0;
    switch (func_801091F0_ovl3()) {
    case 0:
    case 4:
    case 5:
    case 6:
        func_80118F78_ovl3(&g, arg1, 0);
        break;
    case 1:
        func_80118F78_ovl3(&g, arg1, 1);
        break;
    case 7:
        func_80118F78_ovl3(&g, arg1, 3);
        break;
    case 3:
        switch (arg1) {
        case 0x15:
            if (D_80158168 == 0) {
                break;
            }
        case 5:
        case 7:
        case 9:
        case 12:
            func_80118F78_ovl3(&g, arg1, 2);
            break;
        }
        break;
    case 2:
        if (D_801595B2 == 1) {
            switch (arg1) {
            case 7:
            case 12:
            case 0x15:
                func_80118F78_ovl3(&g, arg1, 4);
                break;
            }
        }
        break;
    }
    *arg0 = g;
}
#endif
