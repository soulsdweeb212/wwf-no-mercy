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
