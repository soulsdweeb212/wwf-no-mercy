#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} UnkDF28C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF28C_ovl1 and func_8000A1BC */
UnkDF28C *func_800DF28C_ovl1(s32);
void func_8000A1BC(s32);
#endif

/* func_800DF4F0_ovl1 - name: menuCacheAddText(slot)
 *
 * Puts an already drawn text's slot into the cache, as func_800DF344_ovl1 does for a text it draws: finds the entry
 * whose key is the slot's address and counts one more use, or claims a free one (2 uses, flag "text"). Returns the
 * slot, or NULL when the cache is full (it then frees the slot).
 */
#ifdef TARGET_PC
/* PC: the argument is a drawn text's TextSlot, an s32 on the N64. The cache keeps it under the slot's address, as
 * func_800DF344_ovl1 does; menu_key_text makes that address a key that menu_key_is_text accepts. */
TextSlot *func_800DF4F0_ovl1(TextSlot *slot) {
    MenuKey slotKey = menu_key_text(slot);
    MenuCacheEntry *e;

    e = func_800DF28C_ovl1(slotKey);
    if (e == NULL) {
        e = func_800DF28C_ovl1(MENU_KEY_NONE);
        if (e == NULL) {
            func_8000A1BC(slot);
            return NULL;
        }
        e->key = slotKey;
        e->data = slot;
        e->uses = 2;
        e->flags |= MENU_CACHE_TEXT;
    } else {
        e->uses++;
    }
    return e->data;
}
#else
s32 func_800DF4F0_ovl1(s32 arg0) {
    UnkDF28C *p;

    p = func_800DF28C_ovl1(arg0);
    if (p == NULL) {
        p = func_800DF28C_ovl1(-1);
        if (p == NULL) {
            func_8000A1BC(arg0);
            return 0;
        }
        p->unk0 = arg0;
        p->unk4 = arg0;
        p->unk8 = 2;
        p->unkC |= 2;
    } else {
        p->unk8++;
    }
    return p->unk4;
}
#endif
