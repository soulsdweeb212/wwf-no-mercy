#include "common.h"

typedef struct {
    s32 unk0;
    u8 *unk4;
    s32 unk8;
    s32 unkC;
} Entry;

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80105EA8 and D_80106140 */
extern Entry D_80105EA8[];
extern u8 *D_80106140;
#endif

/* func_800DF42C_ovl1 - name: menuRowGet(id, row)
 *
 * The second table's row: if the row holds the resource id and it is loaded, returns its place in the block
 * D_80106140 (row 0 at the start, row n at 0x20 + n * 0x3C0); otherwise it gives the row to id, marks it "not loaded
 * yet" and returns NULL, so that func_800DF744_ovl1 loads it.
 *
 * Worth knowing:
 *   - It does not test the "not loaded yet" flag: a row whose id matches is returned even before it is loaded
 *     (inferred: the caller asks again a frame later, after the load).
 */
#ifdef TARGET_PC
/* PC: D_80105EA8's entries are port_decls.h's MenuCacheEntry; the key is a resource id. */
u8 *func_800DF42C_ovl1(MenuKey id, s32 row) {
    MenuCacheEntry *entry = &D_80105EA8[row];

    if (id == MENU_KEY_NONE) {
        return NULL;
    }
    if (entry->key != id) {
        entry->key = id;
        entry->flags |= MENU_CACHE_UNLOADED;
        return NULL;
    }
    entry->data = D_80106140;
    if (row != 0) {
        entry->data = D_80106140 + ((row - 1) * 0x3C0 + 0x3E0);
    }
    return entry->data;
}
#else
u8 *func_800DF42C_ovl1(s32 arg0, s32 arg1) {
    if (arg0 == -1) {
        return NULL;
    }
    if (D_80105EA8[arg1].unk0 != arg0) {
        D_80105EA8[arg1].unk0 = arg0;
        D_80105EA8[arg1].unkC |= 1;
        return NULL;
    }
    D_80105EA8[arg1].unk4 = D_80106140;
    if (arg1 != 0) {
        D_80105EA8[arg1].unk4 = D_80106140 + ((arg1-1)*0x3C0+0x3E0);
    }
    return D_80105EA8[arg1].unk4;
}
#endif
