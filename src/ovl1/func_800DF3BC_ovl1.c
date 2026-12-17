#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF2C8_ovl1 and func_800DF344_ovl1 */
Entry *func_800DF2C8_ovl1(s32);
Entry *func_800DF344_ovl1(s32, s32);
#endif

/* func_800DF3BC_ovl1 - name: menuCacheGet(key, flags)
 *
 * The data that key stands for: for a text (negative key), its slot, drawn with flags if it was not drawn yet
 * (func_800DF344_ovl1); for a resource id, the resource's bytes (func_800DF2C8_ovl1). Counts one more use of the entry.
 * Returns NULL for -1, when there is no entry, or when the resource is claimed but not loaded yet (it is then loaded
 * by func_800DF744_ovl1, and a later call finds it).
 *
 * Worth knowing:
 *   - The first call for a resource only claims an entry and returns NULL; the resource appears a frame later
 *     (inferred: func_800DF744_ovl1 runs once a frame).
 */
#ifdef TARGET_PC
/* PC: key is a MenuKey; menu_key_is_text replaces the N64's test of its sign (port_decls.h, MenuKey). The result is
 * the entry's data, a pointer: a text's TextSlot or a resource's bytes. */
void *func_800DF3BC_ovl1(MenuKey key, s32 flags) {
    MenuCacheEntry *e;

    if (key != MENU_KEY_NONE) {
        if (menu_key_is_text(key)) {
            e = func_800DF344_ovl1(key, flags & 0xFFFF);
        } else {
            e = func_800DF2C8_ovl1(key);
        }
        if (e != NULL && !(e->flags & MENU_CACHE_UNLOADED)) {
            e->uses++;
            return e->data;
        }
    }
    return NULL;
}
#else
s32 func_800DF3BC_ovl1(s32 arg0, s32 arg1) {
    Entry *e;

    if (arg0 != -1) {
        if (arg0 < 0) {
            e = func_800DF344_ovl1(arg0, arg1 & 0xFFFF);
        } else {
            e = func_800DF2C8_ovl1(arg0);
        }
        if (e != NULL && !(e->unkC & 1)) {
            e->unk8++;
            return e->unk4;
        }
    }
    return 0;
}
#endif
