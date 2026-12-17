#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80009F6C, func_8000A1BC and func_800DF28C_ovl1 */
s32 func_80009F6C(s32, u16);
void func_8000A1BC(s32);
Entry *func_800DF28C_ovl1(s32);
#endif

#ifdef TARGET_PC
/* PC: the cache keeps a text under the address of its TextSlot, which func_80009F6C returns (negative on the N64, as
 * a text's key is). menu_key_text makes that address a key that menu_key_is_text accepts, as func_800DF570_ovl1
 * expects of a text's entry. */
MenuCacheEntry *func_800DF344_ovl1(MenuKey text, u16 flags) {
    TextSlot *slot = func_80009F6C(text, flags);
    MenuKey slotKey;
    MenuCacheEntry *e;

    if (slot == NULL) {
        return NULL;
    }
    slotKey = menu_key_text(slot);
    e = func_800DF28C_ovl1(slotKey);
    if (e != NULL) {
        return e;
    }
    e = func_800DF28C_ovl1(MENU_KEY_NONE);
    if (e == NULL) {
        func_8000A1BC(slot);
        return NULL;
    }
    e->key = slotKey;
    e->data = slot;
    e->uses = 2;
    e->flags |= MENU_CACHE_TEXT;
    return e;
}
#else
Entry *func_800DF344_ovl1(s32 arg0, u16 arg1) {
    s32 h = func_80009F6C(arg0, arg1);
    Entry *e;

    if (h == 0) {
        return NULL;
    }
    e = func_800DF28C_ovl1(h);
    if (e != NULL) {
        return e;
    }
    e = func_800DF28C_ovl1(-1);
    if (e == NULL) {
        func_8000A1BC(h);
        return NULL;
    }
    e->unk0 = h;
    e->unk4 = h;
    e->unk8 = 2;
    e->unkC |= 2;
    return e;
}
#endif
