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
/* Finds the copy in RAM of the resource arg0 in overlay 1's table of loaded resources: an id from 1 to 0x4C02 through
 * func_800DF2C8_ovl1 (which claims a free entry for an id it does not find, with bit 0 of +0x0C set), a negative one
 * through func_800DF344_ovl1 (with arg1); -1 finds nothing. Returns the entry's data (+0x04) and counts one more use
 * (+0x08), or 0 when there is no entry or bit 0 of its +0x0C is set. */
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
