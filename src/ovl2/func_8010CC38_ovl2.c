#include "common.h"

u8 *func_8010CC10_ovl2(s32, s32);
extern s16 D_80106630;
extern u16 D_80125CC4[];
extern u8 D_80125CF4[];

/* func_8010CC38_ovl2 - name: findLoadedSheetText(id)
 *
 * Finds the text sheet whose ids hold id (D_80125CC4, eight rows of the first id, the last id and the sheet's number)
 * and, when it is the sheet that loadTextSheet (func_8010CCC8_ovl2) loaded last (D_80106630), returns the text
 * (func_8010CC10_ovl2: the offset at entry id - first id of the loaded sheet D_80133CA0); else the empty text
 * D_80125CF4.
 */
u8 *func_8010CC38_ovl2(s32 arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (arg0 >= D_80125CC4[i * 3] && arg0 <= D_80125CC4[i * 3 + 1]) {
            if (i != D_80106630) {
                break;
            }
            return func_8010CC10_ovl2(D_80125CC4[i * 3 + 2], arg0 - D_80125CC4[i * 3]);
        }
    }
    return D_80125CF4;
}
