#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A1BC */
s32 func_8000A1BC(s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801531A4, the record that has all its fields */
extern s32 D_801531AC;
#endif

void func_800DB9A8(void) {
#ifdef TARGET_PC
    if (D_801531A4.tex != 0) {
        func_8000A1BC(SLOT_PTR(TextSlot, D_801531A4.tex));
#else
    if (D_801531AC != 0) {
        func_8000A1BC(D_801531AC);
#endif
    }
}
