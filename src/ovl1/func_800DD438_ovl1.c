#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Item;
typedef struct {
    Item *items;
    u32 count;
} List;
typedef struct {
    List *list;
    s16 unk4;
} Owner;

/* func_800DD438_ovl1 - name: menuPageSlotFree(slot)
 *
 * Frees a page slot and every item of its page whose key has a tag or is a text (any of the key's top four bits
 * set).
 */
#ifdef TARGET_PC
/* PC: the slot, its page and the page's items are port_decls.h's MenuPageSlot, MenuPage and MenuItem. The N64 frees
 * an item whose key has any of its top four bits set: a number tagged by func_800DD5A4_ovl1 (0x10000000) or as digits
 * (0xC0000000), or a text's address (0x80000000 or more). On the PC such a key is MENU_KEY_ITEM_TAG or more, and a
 * text's address is 0x100000000 or more (port_decls.h, MenuKey). */
void func_800DD438_ovl1(MenuPageSlot *arg0) {
    MenuPage *list = arg0->page;
    MenuItem *it = list->items;
    u32 i;

    for (i = 0; i < list->count; i++, it++) {
        if (it->key >= MENU_KEY_ITEM_TAG) {
            it->flags = 0;
            it->key = 0;
        }
    }
    arg0->page = NULL;
    arg0->alpha = 0;
}
#else
void func_800DD438_ovl1(Owner *arg0) {
    List *list = arg0->list;
    Item *it = list->items;
    u32 i;

    for (i = 0; i < list->count; i++, it++) {
        if (it->unk0 & 0xF0000000) {
            it->unk8 = 0;
            it->unk0 = 0;
        }
    }
    arg0->list = NULL;
    arg0->unk4 = 0;
}
#endif
