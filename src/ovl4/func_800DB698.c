#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A1BC */
s32 func_8000A1BC(s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80153194, the record that has all its fields */
extern s32 D_8015319C;
#endif

void func_800DB698(void) {
#ifdef TARGET_PC
    if (D_80153194.tex != 0) {
        func_8000A1BC(SLOT_PTR(TextSlot, D_80153194.tex));
#else
    if (D_8015319C != 0) {
        func_8000A1BC(D_8015319C);
#endif
    }
}
