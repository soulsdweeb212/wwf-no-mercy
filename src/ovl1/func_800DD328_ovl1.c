#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    u16 unk6;
    s32 unk8;
} Unk8010581C;

s32 func_800DD2C8_ovl1(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8010581C */
extern Unk8010581C *D_8010581C;
#endif

/* func_800DD328_ovl1 - name: menuShowPage(page, flags)
 *
 * Asks for page to be shown this frame: if a slot already shows it with the same flags (bits 3 and up), raises its
 * opacity by one fading step (func_800DD2C8_ovl1, at most 0xFF); otherwise gives it a free slot at the first step.
 * Marks the slot as asked. Returns -1, or 0 when every slot is in use.
 */
#ifdef TARGET_PC
/* PC: the slots are port_decls.h's MenuPageSlot, and the page is a pointer (an s32 on the N64). */
s32 func_800DD328_ovl1(MenuPage *page, s32 flags) {
    MenuPageSlot *e;
    s32 i;

    for (i = 0, e = D_8010581C; i < 0x60; i++, e++) {
        if (e->page == page && (e->flags & ~7) == (flags & ~7)) {
            e->flags = flags;
            e->alpha += func_800DD2C8_ovl1(flags & 0xFFFF, 0x20);
            if (e->alpha >= 0xFF) {
                e->alpha = 0xFF;
            }
            e->asked = 1;
            return -1;
        }
    }
    for (i = 0, e = D_8010581C; i < 0x60; i++, e++) {
        if (e->page == NULL) {
            e->page = page;
            e->flags = flags;
            e->asked = 1;
            e->alpha = func_800DD2C8_ovl1(e->flags, 0x20);
            return -1;
        }
    }
    return 0;
}
#else
s32 func_800DD328_ovl1(s32 arg0, s32 arg1) {
    Unk8010581C *e;
    s32 i;

    for (i = 0, e = D_8010581C; i < 0x60; i++, e++) {
        if (e->unk0 == arg0 && (e->unk6 & ~7) == (arg1 & ~7)) {
            e->unk6 = arg1;
            e->unk4 += func_800DD2C8_ovl1(arg1 & 0xFFFF, 0x20);
            if (e->unk4 >= 0xFF) {
                e->unk4 = 0xFF;
            }
            e->unk8 = 1;
            return -1;
        }
    }
    for (i = 0, e = D_8010581C; i < 0x60; i++, e++) {
        if (e->unk0 == 0) {
            e->unk0 = arg0;
            e->unk6 = arg1;
            e->unk8 = 1;
            e->unk4 = func_800DD2C8_ovl1(e->unk6, 0x20);
            return -1;
        }
    }
    return 0;
}
#endif
