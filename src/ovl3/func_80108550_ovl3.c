#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360, the screens (MenuScreen) */
typedef struct {
    void *unk0;
    u16 unk4;
    s16 unk6;
    u8 pad8[0x130];
} Menu;

extern Menu D_80158360[];
#endif

void func_80108550_ovl3(void) {
    s32 i;

    for (i = 0; i < 0x2B; i++) {
        D_80158360[i].unk6 = 0;
    }
}
