#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

s32 func_80009F6C(s32, u16);
void func_8000A1BC(s32);
Entry *func_800DF28C_ovl1(s32);

/* func_800DF344_ovl1 - name: menuCacheClaimText(text, flags)
 *
 * Draws the text (func_80009F6C, which gives the text's slot, or reuses one already drawn with the same flags) and
 * finds the cache entry of that slot, or claims a free one for it: the new entry's key and data are both the slot's
 * address, with 2 uses and the flag "text" (bit 1). Returns the entry, or NULL when the text could not be drawn or the
 * cache is full (it then frees the slot with func_8000A1BC).
 *
 * Terms:
 *   text   a key that is negative on the N64: the address of the text's characters, or a number tagged 0xC0000000.
 *
 * Worth knowing:
 *   - The cache keeps a text under its slot's address, not under the key it was asked for.
 */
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
