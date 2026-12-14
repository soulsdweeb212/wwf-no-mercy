#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80009F6C, func_8000A1BC and func_8000A830 */
s32 func_80009F6C(s32, s32);
void func_8000A1BC(s32);
s32 func_8000A830(s16, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80153194, the record that has all its fields */
extern s16 D_80153194;
extern s32 D_8015319C;
#endif
extern s16 D_801531A0;
extern s16 D_801531A2;

void func_800DB8AC(s16 arg0, s16 arg1) {
    if (D_801531A0 != arg0) {
#ifdef TARGET_PC
        D_80153194.id = -1;
#else
        D_80153194 = -1;
#endif
        D_801531A2 = 0;
#ifdef TARGET_PC
        if (D_80153194.tex != 0) {
#else
        if (D_8015319C != 0) {
#endif
            D_801531A0 = 0x1000;
#ifdef TARGET_PC
            func_8000A1BC(SLOT_PTR(TextSlot, D_80153194.tex));
            D_80153194.tex = 0;
#else
            func_8000A1BC(D_8015319C);
            D_8015319C = 0;
#endif
            return;
        }
        D_801531A0 = arg0;
#ifdef TARGET_PC /* on PC, the text's address goes through an integer as wide as a pointer */
        D_80153194.tex = PTR_SLOT(func_80009F6C((uptr)func_8000A830(arg0, arg1), 0x30));
#else
        D_8015319C = func_80009F6C(func_8000A830(arg0, arg1), 0x30);
#endif
        return;
    }
    if (D_801531A0 >= 0) {
        D_801531A2 = 1;
    }
}
