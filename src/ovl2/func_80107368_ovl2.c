#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 3 uses 0x80148494 and 0x80147F60 for variables of its own; overlay 2's are D_80148494_ovl2 and
 * D_80147F60_ovl2, places inside its picture cache (port_decls.h). */
#define D_80148494 D_80148494_ovl2
#define D_80147F60 D_80147F60_ovl2
#endif
#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} Ent;

typedef struct {
    Ent *unk0;
    u32 unk4;
} Page;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DC3C0_ovl1, func_800DD094_ovl1 and func_800DD740_ovl1 */
void func_800DC3C0_ovl1(Gfx **, s32, s16, s16, s16, u16, u16);
void func_800DD094_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
s32 func_800DD740_ovl1(s32);
#endif
void func_800DE4D4_ovl1(Gfx **, s32, s32, s32, s32, s32, s32);
void func_80107194_ovl2(Gfx **, s32);
void func_8010719C_ovl2(Gfx **, s32);
#ifndef TARGET_PC /* on PC, port_decls.h makes both places inside overlay 2's picture cache D_80146DC0 */
extern u16 D_80147F60[];
extern u16 D_80148494[];
#endif

/* func_80107368_ovl2 - name: drawMenuPage(gfx, page, alpha, flags)
 *
 * Draws the items of one of overlay 1's menu pages at alpha: each item is a key with a place and flags. A key that
 * names a text (negative) and overlay 1's codes 0xF0CF to 0xF952 go to func_800DD094_ovl1; the other codes by their
 * second byte: 0xF0xx a code and flags from the table D_80148494, 0x00xx a picture from D_80147F60
 * (func_800DC3C0_ovl1), 0x30xx nothing (func_80107194_ovl2), 0x7Bxx a strip of pictures (func_8010719C_ovl2), 0x0Axx
 * func_800DE4D4_ovl1.
 *
 * Terms:
 *   menu page   a list of 12-byte items {key, x, y, flags} that overlay 1 keeps in a page slot until it has faded
 *               out (menuPageSlotFree, func_800DD438_ovl1, frees it).
 *   key         what an item draws: a text's address, a number drawn as digits (bit 30 set), or one of overlay 1's
 *               codes; the item tag 0x10000000 is cleared before the key is read.
 *
 * Worth knowing:
 *   - D_80148494 and D_80147F60 lie inside overlay 2's picture cache D_80146DC0 (+0x16D4 and +0x11A0 of its first
 *     0x1830-byte buffer): tables inside whatever picture that buffer holds (inferred). Overlay 3 keeps data of its
 *     own at those addresses (its func_8012AFB0_ovl3 reads D_80147F60 too).
 *   - The mask 0xEFFFFFFF also runs over a text's key; it changes nothing there (an address 0x80xxxxxx and a number
 *     0xC0xxxxxx have bit 28 clear).
 */
#ifdef TARGET_PC
/* PC: the page is a MenuPage of MenuItems (port_decls.h), which the N64 file reads through its views Page and Ent (unk0
 * the key, unk4 x, unk6 y, unk8 flags); a MenuKey is as wide as a pointer. A key that names a text (menu_key_is_text,
 * the N64's id < 0) goes on whole: the N64's mask 0xEFFFFFFF clears the item tag MENU_KEY_ITEM_TAG, which a text's
 * N64 address (0x80xxxxxx) and a tagged number (0xC0xxxxxx) do not have, and on the PC it would cut a text's address.
 * The other keys are numbers below 0x80000000, masked as on the N64. A text from func_800DD740_ovl1 goes on as its
 * key (menu_key_text). */
void func_80107368_ovl2(Gfx **gfx, MenuPage *page, s32 alpha, s32 flags) {
    Gfx *g = *gfx;
    MenuItem *item;
    u32 i;
    s32 id;
    MenuKey text;

    GW(g++, 0xFA000000, alpha & 0xFF);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    for (i = 0, item = page->items; i < page->count; i++, item++) {
        id = item->key & 0xEFFFFFFF;
        if (menu_key_is_text(item->key)) {
            func_800DD094_ovl1(&g, item->key, item->x, item->y, alpha, item->flags, flags);
        } else if (id >= 0xF0CF && id < 0xF953) {
            text = menu_key_text(func_800DD740_ovl1(id));
            func_800DD094_ovl1(&g, text, item->x, item->y, alpha, item->flags, flags);
        } else {
            switch ((u32)item->key & 0xFF00) {
            case 0xF000:
                text = menu_key_text(func_800DD740_ovl1(D_80148494[(id - 0xF000) * 2]));
                func_800DD094_ovl1(&g, text, item->x, item->y, alpha, D_80148494[(id - 0xF000) * 2 + 1] | item->flags,
                                   flags);
                break;
            case 0:
                func_800DC3C0_ovl1(&g, D_80147F60[id], item->x, item->y, alpha, item->flags, flags);
                break;
            case 0x3000:
                func_80107194_ovl2(&g, id);
                break;
            case 0x7B00:
                func_8010719C_ovl2(&g, id);
                break;
            case 0xA00:
                func_800DE4D4_ovl1(&g, item->key & 0xF, item->x, item->y, alpha, item->flags, flags);
                break;
            }
        }
    }
    *gfx = g;
}
#else
void func_80107368_ovl2(Gfx **arg0, Page *arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    Ent *e;
    u32 i;
    s32 id;

    GW(g++, 0xFA000000, arg2 & 0xFF);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    for (i = 0, e = arg1->unk0; i < arg1->unk4; i++, e++) {
        id = e->unk0 & 0xEFFFFFFF;
        if (id < 0) {
            func_800DD094_ovl1(&g, id, e->unk4, e->unk6, arg2, e->unk8, arg3);
        } else if (id >= 0xF0CF && id < 0xF953) {
            func_800DD094_ovl1(&g, func_800DD740_ovl1(id), e->unk4, e->unk6, arg2, e->unk8, arg3);
        } else {
            switch ((u32)e->unk0 & 0xFF00) {
            case 0xF000:
                func_800DD094_ovl1(&g, func_800DD740_ovl1(D_80148494[(id - 0xF000) * 2]), e->unk4, e->unk6, arg2, D_80148494[(id - 0xF000) * 2 + 1] | e->unk8, arg3);
                break;
            case 0:
                func_800DC3C0_ovl1(&g, D_80147F60[id], e->unk4, e->unk6, arg2, e->unk8, arg3);
                break;
            case 0x3000:
                func_80107194_ovl2(&g, id);
                break;
            case 0x7B00:
                func_8010719C_ovl2(&g, id);
                break;
            case 0xA00:
                func_800DE4D4_ovl1(&g, e->unk0 & 0xF, e->unk4, e->unk6, arg2, e->unk8, arg3);
                break;
            }
        }
    }
    *arg0 = g;
}
#endif
