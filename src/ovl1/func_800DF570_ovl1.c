#include "common.h"

typedef struct Entry {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    s32 unkC;
} Entry;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and func_8000A1BC */
void func_8000093C(void *);
void func_8000A1BC(void *);
#endif

/* func_800DF570_ovl1 - name: menuCacheFree(entry)
 *
 * Frees a cache entry: a resource's bytes go back to the heap (unless it was never loaded), a text's slot to the text
 * table (func_8000A1BC). The entry becomes free (key -1).
 */
#ifdef TARGET_PC
/* PC: the entry is port_decls.h's MenuCacheEntry; menu_key_is_text replaces the N64's test of the key's sign. */
void func_800DF570_ovl1(MenuCacheEntry *entry) {
    if (!menu_key_is_text(entry->key)) {
        if (!(entry->flags & MENU_CACHE_UNLOADED)) {
            func_8000093C(entry->data);
        }
    } else {
        func_8000A1BC(entry->data);
    }
    entry->key = MENU_KEY_NONE;
    entry->flags = 0;
    entry->data = NULL;
}
#else
void func_800DF570_ovl1(Entry *entry) {
    if (entry->unk0 >= 0) {
        if (!(entry->unkC & 1)) {
            func_8000093C(entry->unk4);
        }
    } else {
        func_8000A1BC(entry->unk4);
    }
    entry->unk0 = -1;
    entry->unkC = 0;
    entry->unk4 = 0;
}
#endif
