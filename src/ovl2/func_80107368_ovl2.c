#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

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

void func_800DC3C0_ovl1(Gfx **, s32, s16, s16, s16, u16, u16);
void func_800DD094_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
s32 func_800DD740_ovl1(s32);
void func_800DE4D4_ovl1(Gfx **, s32, s32, s32, s32, s32, s32);
void func_80107194_ovl2(Gfx **, s32);
void func_8010719C_ovl2(Gfx **, s32);
extern u16 D_80147F60[];
extern u16 D_80148494[];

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
