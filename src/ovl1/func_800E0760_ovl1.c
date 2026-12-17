#include "common.h"

typedef struct {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    s32 unkC;
} Entry;

#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056F0 and D_80105B70 */
extern Entry D_801056F0[];
extern u8 *D_80105B70;
#endif

/* func_800E0760_ovl1 - name: menuRow2Get(id, row)
 *
 * As func_800DF42C_ovl1, for the third table D_801056F0: row n lies at n * 0x830 in the block D_80105B70.
 */
#ifdef TARGET_PC
/* PC: D_801056F0's entries are port_decls.h's MenuCacheEntry; the key is a resource id. */
u8 *func_800E0760_ovl1(MenuKey id, s32 row) {
    MenuCacheEntry *entry = &D_801056F0[row];

    if (id == MENU_KEY_NONE) {
        return NULL;
    }
    if (entry->key != id) {
        entry->key = id;
        entry->flags |= MENU_CACHE_UNLOADED;
        return NULL;
    }
    entry->data = D_80105B70;
    if (row != 0) {
        entry->data = D_80105B70 + row * 0x830;
    }
    return entry->data;
}
#else
u8 *func_800E0760_ovl1(s32 arg0, s32 arg1) {
    if (arg0 == -1) {
        return NULL;
    }
    if (D_801056F0[arg1].unk0 != arg0) {
        D_801056F0[arg1].unk0 = arg0;
        D_801056F0[arg1].unkC |= 1;
        return NULL;
    }
    D_801056F0[arg1].unk4 = D_80105B70;
    if (arg1 != 0) {
        D_801056F0[arg1].unk4 = D_80105B70 + arg1*0x830;
    }
    return D_801056F0[arg1].unk4;
}
#endif
