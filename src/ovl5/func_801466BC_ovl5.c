#include "common.h"

#ifdef TARGET_PC
/* PC: D_8016D8A4 to D_8016D8D0 are fields of the list D_8016D8A0 (port_decls.h's ScrollList). */
#define D_8016D8A4 (D_8016D8A0.rows)
#define D_8016D8A8 (D_8016D8A0.x)
#define D_8016D8CC (D_8016D8A0.arg)
#define D_8016D8D0 (D_8016D8A0.draw)
#else
extern s32 D_8016D8A4;
extern s32 D_8016D8A8;
extern void *D_8016D8CC;
extern s32 (*D_8016D8D0)(s32, s32, void *);
#endif
extern s32 D_8016D8D4;
extern s32 D_8016D8D8;
extern s32 D_8016D8E0;
extern u8 D_8016D8E9[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif

void func_801466BC_ovl5(void) {
    s32 row = D_8016D8D4 - D_8016D8D8;
    s32 n = D_8016D8A4 - D_8016D8E0;
    f32 x, y;

    if (row < n + 1) {
        row += D_8016D8E0;
    } else {
        row -= n + 1;
    }
#ifdef TARGET_PC
    /* PC: the two floats' addresses pass whole (func_801409D4_ovl5 takes pointer-wide values). */
    func_801409D4_ovl5(2, row, 0x20, (intptr_t)&x, (intptr_t)&y, 0);
#else
    func_801409D4_ovl5(2, row, 0x20, &x, &y, 0);
#endif
    x = D_8016D8A8;
    D_8016D8E9[row] = D_8016D8D0(row, D_8016D8D4, D_8016D8CC);
    func_801409D4_ovl5(2, row, 4, (s32)x, (s32)y, 1);
    func_801409D4_ovl5(2, row, 0x23, 1, D_8016D8E9[row], 1);
    func_801409D4_ovl5(2, row, 1, 0x8005, 0, 1);
}
