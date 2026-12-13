#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and func_8000A1BC */
s32 func_8000093C(s32);
s32 func_8000A1BC(s32 *);
#endif
s32 func_8000A280();
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091C84, and D_8009EDD8 is a pointer (below) */
extern s32 D_80091C84;
extern s32 D_8009EDD8;
#endif

#ifdef TARGET_PC
/* PC: the same walk over the table's 128 entries. The table and the entries' first words are addresses. */
extern u8 *D_8009EDD8;

void func_8000A5C4(void) {
    s32 i;

    func_8000A280();
    for (i = 0; i < 0x80; i++) {
        if (D_80091C84[i].text != 0) {
            func_8000A1BC(&D_80091C84[i]);
        }
    }
    func_8000093C(D_8009EDD8);
    func_8000093C(D_80091C84);
}
#else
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
#endif
