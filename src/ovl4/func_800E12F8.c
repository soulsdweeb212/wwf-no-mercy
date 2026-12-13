#include "common.h"

extern u8 D_800A10E4[];
extern s32 D_800A9950;
extern u8 D_80144AF4[];
extern s16 D_8015462C;
extern s16 D_8015462E;
extern s16 D_801594D0;
extern s16 D_801594D4;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DCC74 */
void func_800DCC74(void *);
#endif

void func_800E12F8(s32 arg0) {
    if (D_801594D0 == 0) {
        D_8015462E = 0x1E;
        if (arg0 & 0x8000) D_8015462C = 4;
        else if (arg0 & 0x20000) D_8015462C = 7;
        else if (arg0 & 0x680000) D_8015462C = 2;
        else if (arg0 & 0x100000) D_8015462C = 5;
        else if (arg0 & 0x1000) {
            D_8015462C = 6;
            D_8015462E = 0;
        } else if (arg0 & 0x4000) {
            D_8015462C = 0;
        } else if (arg0 & 0x2000) D_8015462C = 1;
        else if (arg0 & 0x10000) D_8015462C = 3;
        if (*(s32 *)(D_800A10E4 + 8) & 0x400) {
            if (D_8015462C == 0 && (arg0 & 0x1000)) {
                D_8015462C = 6;
                D_8015462E = 0;
            }
            if ((D_800A9950 & 0x100000) && !(*(s32 *)(D_800A10E4 + 8) & 1)) {
                func_800DCC74(D_80144AF4);
                D_8015462C = -1;
            }
            D_801594D0 = 1;
            D_801594D4 = 1;
        }
    }
}
