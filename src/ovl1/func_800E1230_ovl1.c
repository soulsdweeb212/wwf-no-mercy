#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
u8 *func_800DF3BC_ovl1(s32, s32);
#endif
#ifdef TARGET_PC
/* PC: the type of func_8000A3B8's definition (a cursor of port.h's Gfx). */
void func_8000A3B8(Gfx **);
#else
void func_8000A3B8(u32 **);
#endif

/* func_800E1230_ovl1 - name: getTextWithPalette(gfx, text, unused, flags)
 *
 * For a text (a key that is negative on the N64), finds it in the cache and writes the commands of the texts' palette
 * (func_8000A3B8); returns its slot, or NULL (nothing written) for any other key or when it is not ready.
 */
#ifdef TARGET_PC
/* PC: text is a MenuKey; menu_key_is_text replaces the N64's test of its sign (port_decls.h). The cursor is a Gfx
 * pointer, and the result the text's TextSlot. */
TextSlot *func_800E1230_ovl1(Gfx **dl, MenuKey text, s32 c, s32 flags) {
    Gfx *g = *dl;
    TextSlot *slot;

    (void)c; /* not read, as on the N64 */
    if (!menu_key_is_text(text)) {
        return NULL;
    }
    slot = func_800DF3BC_ovl1(text, flags);
    if (slot == NULL) {
        return NULL;
    }
    func_8000A3B8(&g);
    *dl = g;
    return slot;
}
#else
u8 *func_800E1230_ovl1(u32 **dl, s32 a, s32 c, s32 b) {
    u32 *g = *dl;
    u8 *v;
    if (a >= 0) {
        return 0;
    }
    v = func_800DF3BC_ovl1(a, b);
    if (v == 0) {
        return 0;
    }
    func_8000A3B8(&g);
    *dl = g;
    return v;
}
#endif
