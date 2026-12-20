#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F50CC as rows of PictureShow */
extern s16 *D_800F50CC[];
#endif
extern s32 D_800F5510;
extern s32 D_80125824;
extern s32 D_80133C20;
extern s32 D_80133C24;
extern s16 *D_80133C28;
extern s32 D_8015CD14;
extern s32 D_8015CD4C[2];

s16 *func_8010C998_ovl2(s32 arg0) {
    s32 v;
    s16 *p;

    if (arg0 < 0) {
        if (D_80133C28 != NULL) {
            D_8015CD4C[0] = D_80133C28[D_80133C20];
            if (D_80133C28[D_80133C20 + 2] < 0) {
                D_8015CD4C[1] = D_80133C28[D_80133C28[D_80133C20 + 3] * 2];
            } else {
                D_8015CD4C[1] = D_80133C28[D_80133C20 + 2];
            }
            if ((D_80133C28[D_80133C20 + 1] & 0x8000) && D_80125824 != 0) {
                D_8015CD14 = 0xFF - D_80125824 * 255 / (D_80133C28[D_80133C20 + 1] & 0xFFF);
            } else {
                D_8015CD14 = 0xFF;
            }
        }
    } else {
        if (arg0 == 0 || arg0 >= 0x3A) {
            D_80133C28 = NULL;
            D_800F5510 = 0;
            D_80133C24 = 0;
        } else {
            D_80133C24 = arg0;
#ifdef TARGET_PC
            /* PC: D_800F50CC is a table of PictureShow (port_decls.h), 12 bytes a row on the N64, where the N64 C steps
             * three words a row; the PC takes the row's frames. */
            D_80133C28 = D_800F50CC[arg0].frames;
#else
            D_80133C28 = D_800F50CC[arg0 * 3];
#endif
        }
        D_80125824 = 0;
        D_80133C20 = 0;
    }
    return D_80133C28;
}
