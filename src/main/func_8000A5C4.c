#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and func_8000A1BC */
s32 func_8000093C(s32);
s32 func_8000A1BC(s32 *);
#endif
s32 func_8000A280();
extern s32 D_80091C84;
extern s32 D_8009EDD8;

void func_8000A5C4(void) {
    s32 *entry;
    s32 offset;
    s32 i;

    func_8000A280();
    i = 0;
    offset = 0;
    do {
        entry = offset + D_80091C84;
        i += 1;
        if (*entry != 0) {
            func_8000A1BC(entry);
        }
        offset += 0x1C;
    } while (i < 0x80);
    func_8000093C(D_8009EDD8);
    func_8000093C(D_80091C84);
}
