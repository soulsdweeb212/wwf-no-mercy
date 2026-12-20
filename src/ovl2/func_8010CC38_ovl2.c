#include "common.h"

u8 *func_8010CC10_ovl2(s32, s32);
extern s16 D_80106630;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80125CC4 as rows of TextSheet */
extern u16 D_80125CC4[];
#endif
extern u8 D_80125CF4[];

/* func_8010CC38_ovl2 - name: findLoadedSheetText(id)
 *
 * Finds the text sheet whose ids hold id (D_80125CC4, eight rows of the first id, the last id and the sheet's number)
 * and, when it is the sheet that loadTextSheet (func_8010CCC8_ovl2) loaded last (D_80106630), returns the text
 * (func_8010CC10_ovl2: the offset at entry id - first id of the loaded sheet D_80133CA0); else the empty text
 * D_80125CF4.
 */
#ifdef TARGET_PC
/* PC: D_80125CC4 is a table of TextSheet (port_decls.h): the N64 C steps three u16 a row and reads the fields by their
 * place, the PC by their names. The PC definition uses the name of its prototype in port_decls.h. */
u8 *func_8010CC38_ovl2(s32 id) {
    s32 i;

    for (i = 0; i < 8; i++) {
        TextSheet *sheet = &D_80125CC4[i];
        if (id >= sheet->firstId && id <= sheet->lastId) {
            if (i != D_80106630) {
                break;
            }
            return func_8010CC10_ovl2(sheet->resourceId, id - sheet->firstId);
        }
    }
    return D_80125CF4;
}
#else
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
#endif
