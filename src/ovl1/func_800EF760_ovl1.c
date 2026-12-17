#include "common.h"

u8 *func_8010CC38_ovl2(void);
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
u8 *func_800EF760_ovl1(void) {
    if (D_80106630 < 0) {
        return D_80102B40;
    }
    return func_8010CC38_ovl2();
}
