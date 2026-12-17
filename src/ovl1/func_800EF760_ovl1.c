#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010CC38_ovl2 with the parameter of its definition */
u8 *func_8010CC38_ovl2(void);
#endif
extern u8 D_80102B40[];
extern s16 D_80106630;

/* func_800EF760_ovl1 - name: findSheetText(code)
 *
 * The text of code from overlay 2's sheet (func_8010CC38_ovl2), or the empty text D_80102B40 when no sheet is set
 * (D_80106630 < 0).
 *
 * Worth knowing:
 *   - The N64 function takes no parameter: func_8010CC38_ovl2 gets its caller's a0 (func_800F00C0_ovl1 loads
 *     D_801066E0).
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameter, and calls func_8010CC38_ovl2 (overlay 2, which is loaded beside overlay 1
 * whenever D_80106630 is 0 or more, inferred) with none: that gets the a0 of this function's caller,
 * func_800F00C0_ovl1, which passes D_801066E0, still in a0 (no instruction before the jal writes it). The PC takes it
 * and passes it on. */
u8 *func_800EF760_ovl1(s32 arg0) {
    if (D_80106630 < 0) {
        return D_80102B40;
    }
    return func_8010CC38_ovl2(arg0);
}
#else
u8 *func_800EF760_ovl1(void) {
    if (D_80106630 < 0) {
        return D_80102B40;
    }
    return func_8010CC38_ovl2();
}
#endif
