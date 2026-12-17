#include "common.h"

typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF28C_ovl1 */
Entry *func_800DF28C_ovl1(u32);
#endif

/* func_800DF2C8_ovl1 - name: menuCacheClaimResource(id)
 *
 * Finds the cache entry of the resource id, or claims a free one for it: the new entry gets the id, 2 uses and the
 * flag "not loaded yet" (bit 0), so that func_800DF744_ovl1 loads it at the next chance. Returns the entry, or NULL
 * when id is not a resource id (0, or above 0x4C02) or the cache is full.
 *
 * Worth knowing:
 *   - The test of id against -1 can never hold, because -1 is already above 0x4C02 as an unsigned number.
 */
#ifdef TARGET_PC
/* PC: the cache's entries are port_decls.h's MenuCacheEntry, and a key is a MenuKey. A text's address is never a
 * resource id here either: it is 0x100000000 or more (port_decls.h, MenuKey). */
MenuCacheEntry *func_800DF2C8_ovl1(MenuKey id) {
    MenuCacheEntry *e;

    if (id == 0 || id >= 0x4C03) {
        return NULL;
    }
    if (id == MENU_KEY_NONE) {
        return NULL;
    }
    e = func_800DF28C_ovl1(id);
    if (e != NULL) {
        return e;
    }
    e = func_800DF28C_ovl1(MENU_KEY_NONE);
    if (e == NULL) {
        return NULL;
    }
    e->key = id;
    e->uses = 2;
    e->flags |= MENU_CACHE_UNLOADED;
    return e;
}
#else
Entry *func_800DF2C8_ovl1(u32 arg0) {
    Entry *e;

    if (arg0 == 0 || arg0 >= 0x4C03) {
        return NULL;
    }
    if (arg0 == -1) {
        return NULL;
    }
    e = func_800DF28C_ovl1(arg0);
    if (e != NULL) {
        return e;
    }
    e = func_800DF28C_ovl1(-1);
    if (e == NULL) {
        return NULL;
    }
    e->unk0 = arg0;
    e->unk8 = 2;
    e->unkC |= 1;
    return e;
}
#endif
