#include "common.h"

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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38, func_800DC3C0_ovl1, func_800DD094_ovl1 and func_800DD740_ovl1 */
s32 func_8000AE38(s32);
void func_800DC3C0_ovl1(Gfx **, s32, s16, s16, s16, u16, u16);
void func_800DD094_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
s32 func_800DD740_ovl1(s32);
#endif
void func_800DE4D4_ovl1(Gfx **, s32, s32, s32, s32, s32, s32);
void func_80113A30_ovl3(Gfx **, s32, s32, s32);
void func_801144EC_ovl3(Gfx **, s32, s32);
void func_80116A18_ovl3(Gfx **, s32, s32, s32);
#ifdef TARGET_PC
/* PC: the types of the three definitions. func_8011733C_ovl3 reads none of the five arguments that the N64 passes it,
 * func_80117344_ovl3 not the fourth; func_8011750C_ovl3 takes an s32 where the N64 C passes a u16, of which it uses only
 * the low 16 bits (it tests 0x700 and passes the value on to overlay 1 as a u16). */
void func_8011733C_ovl3(void);
void func_80117344_ovl3(Gfx **arg0, s32 frame, s32 y);
void func_8011750C_ovl3(Gfx **arg0, s32 arg1, s16 arg2, s32 arg3);
#else
void func_8011733C_ovl3(Gfx **, s32, Ent *, s32, s32);
void func_80117344_ovl3(Gfx **, s32, s32, u16);
void func_8011750C_ovl3(Gfx **, s32, s16, u16);
#endif
void func_80117630_ovl3(Gfx **);
extern u16 D_80147F60[];
extern u16 D_80148494[];

/* func_80117714_ovl3 - name: drawPageItems(gfx, page, alpha, flags)
 *
 * Overlay 3's twin of overlay 2's func_80107368_ovl2: draws the items of one of overlay 1's menu pages at alpha. A key
 * that names a text, and the codes 0xF0CF to 0xF952, go to func_800DD094_ovl1; the other codes by their second byte:
 * 0xF0xx a code and flags from D_80148494, 0x00xx a picture from D_80147F60 (0x000F: func_80117630_ovl3), 0x31xx a
 * wrestler's facts (func_801144EC_ovl3, func_80113A30_ovl3), 0x22xx a result row (func_80116A18_ovl3), 0x15xx an
 * animation frame, 0x13xx a wins line, 0x0Axx func_800DE4D4_ovl1; 0x21xx, 0x79xx and 0x70xx draw nothing.
 *
 * Terms:
 *   menu page   a list of items {key, x, y, flags} that overlay 1 keeps in a page slot until it has faded out.
 *
 * Worth knowing:
 *   - The mask 0xEFFFFFFF clears the item tag 0x10000000; a text's key does not have it.
 */
#ifdef TARGET_PC
/* PC: the page is a MenuPage of MenuItems (port_decls.h), which the N64 file reads through its views Page and Ent (unk0
 * the key, unk4 x, unk6 y, unk8 flags); a MenuKey is as wide as a pointer. As in overlay 2's twin of this function,
 * func_80107368_ovl2: a key that names a text (menu_key_is_text, the N64's id < 0) goes on whole, because the N64's
 * mask 0xEFFFFFFF clears the item tag MENU_KEY_ITEM_TAG, which a text's N64 address (0x80xxxxxx) and a tagged number
 * (0xC0xxxxxx) do not have, and on the PC it would cut a text's address. The other keys are numbers below 0x80000000,
 * masked as on the N64. A text from func_800DD740_ovl1 goes on as its key (menu_key_text). */
void func_80117714_ovl3(Gfx **gfx, MenuPage *page, s32 alpha, s32 flags) {
    Gfx *g = *gfx;
    MenuItem *item;
    u32 i;
    s32 id;
    s32 n;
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
            case 0x2100:
            case 0x7900:
                break;
            case 0xF000:
                text = menu_key_text(func_800DD740_ovl1(D_80148494[(id - 0xF000) * 2]));
                func_800DD094_ovl1(&g, text, item->x, item->y, alpha, D_80148494[(id - 0xF000) * 2 + 1] | item->flags,
                                   flags);
                break;
            case 0x3100:
                n = item->key & 0xFF;
                func_801144EC_ovl3(&g, alpha, func_8000AE38(n));
                func_80113A30_ovl3(&g, func_8000AE38(n), ((u32)id >> 16) & 3, alpha);
                break;
            case 0x2200:
                func_80116A18_ovl3(&g, item->key & 0xFF, item->y, alpha);
                break;
            case 0x7000:
                func_8011733C_ovl3();
                break;
            case 0xA00:
                func_800DE4D4_ovl1(&g, item->key & 0xF, item->x, item->y, alpha, item->flags, flags);
                break;
            case 0x1500:
                func_80117344_ovl3(&g, item->key & 0xFF, item->y);
                break;
            case 0x1300:
                func_8011750C_ovl3(&g, item->key & 0xFF, item->y, item->flags);
                break;
            case 0:
                if (id == 0xF) {
                    func_80117630_ovl3(&g);
                } else {
                    func_800DC3C0_ovl1(&g, D_80147F60[id], item->x, item->y, alpha, item->flags, flags);
                }
                break;
            }
        }
    }
    *gfx = g;
}
#else
void func_80117714_ovl3(Gfx **arg0, Page *arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    Ent *e;
    u32 i;
    s32 id;
    s32 n;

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
            case 0x2100:
            case 0x7900:
                break;
            case 0xF000:
                func_800DD094_ovl1(&g, func_800DD740_ovl1(D_80148494[(id - 0xF000) * 2]), e->unk4, e->unk6, arg2, D_80148494[(id - 0xF000) * 2 + 1] | e->unk8, arg3);
                break;
            case 0x3100:
                n = e->unk0 & 0xFF;
                func_801144EC_ovl3(&g, arg2, func_8000AE38(n));
                func_80113A30_ovl3(&g, func_8000AE38(n), ((u32)id >> 16) & 3, arg2);
                break;
            case 0x2200:
                func_80116A18_ovl3(&g, e->unk0 & 0xFF, e->unk6, arg2);
                break;
            case 0x7000:
                func_8011733C_ovl3(&g, e->unk0 & 0xFF, e, arg2, arg3);
                break;
            case 0xA00:
                func_800DE4D4_ovl1(&g, e->unk0 & 0xF, e->unk4, e->unk6, arg2, e->unk8, arg3);
                break;
            case 0x1500:
                func_80117344_ovl3(&g, e->unk0 & 0xFF, e->unk6, e->unk8);
                break;
            case 0x1300:
                func_8011750C_ovl3(&g, e->unk0 & 0xFF, e->unk6, e->unk8);
                break;
            case 0:
                if (id == 0xF) {
                    func_80117630_ovl3(&g);
                } else {
                    func_800DC3C0_ovl1(&g, D_80147F60[id], e->unk4, e->unk6, arg2, e->unk8, arg3);
                }
                break;
            }
        }
    }
    *arg0 = g;
}
#endif
