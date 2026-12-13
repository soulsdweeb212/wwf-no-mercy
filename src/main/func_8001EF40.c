#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D3F8 */
s32 func_8000D3F8(s32 *, s32 *);
#endif
#ifndef TARGET_PC /* on PC, declared below with the types of their records */
extern s32 D_800771D0;
extern s32 D_80077C20;
#endif
extern s32 D_80077EC0;

#ifdef TARGET_PC
/* PC: the N64 code steps through the twelve pairs of records by their sizes there, 0xDC and 0x34 bytes, with the
 * addresses in int variables. The second array's records are port.h's ModelPart, which is larger here. */
extern u8 D_800771D0[][0xDC];
extern ModelPart D_80077C20[12];

void func_8001EF40(void) {
    u32 i;

    if (D_80077EC0) {
        for (i = 0; i < 12; i++) {
            func_8000D3F8(D_800771D0[i], &D_80077C20[i]);
        }
    }
}
#else
void func_8001EF40(void) {
    s32 *obj;
    s32 *man;
    unsigned i;

    if (D_80077EC0) {
        register i = 0;
        register obj = &D_80077C20;
        register man = &D_800771D0;
        do {
            func_8000D3F8(man, obj);
            obj += 0x34;
            i += 1;
            man += 0xDC;
        } while (0xCU > i);
    }
}
#endif
