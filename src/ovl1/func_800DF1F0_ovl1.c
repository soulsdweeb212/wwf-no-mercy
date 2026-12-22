#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, D_80104D30, D_80105B70, D_80105EA8 and D_80106140 */
void *func_800007D4(s32);
extern Entry D_80104D30[];
extern void *D_80105B70;
extern Entry D_80105EA8[];
extern void *D_80106140;
#endif

/* func_800DF1F0_ovl1 - name: menuCacheInit()
 *
 * Empties overlay 1's cache and its second table, and allocates the two heap blocks that the second and third
 * tables keep their resources in.
 *
 * Terms:
 *   cache        D_80104D30, 0x80 entries of {key, data, uses, flags}.
 *   second table D_80105EA8, 0x28 entries of the same kind, for resources kept in rows of the block D_80106140
 *                (0x9620 bytes: row 0 at its start, row n at 0x20 + n * 0x3C0).
 *   third table  D_801056F0, 0x12 entries, rows of 0x830 bytes in the block D_80105B70 (0x9360 bytes).
 *
 * Worth knowing:
 *   - It does not empty the third table, D_801056F0.
 *   - A free entry has key -1, data 0 and flags 0.
 */
#ifdef TARGET_PC
/* PC: the tables' entries are port_decls.h's MenuCacheEntry, whose key and data take 8 bytes each. The N64 walks both
 * tables with one pointer; the PC gives each table a pointer of its own, so each one only ever points into its table. */
void func_800DF1F0_ovl1(void) {
    MenuCacheEntry *cacheEntry;
    MenuCacheEntry *rowEntry;
    s32 i;

    for (cacheEntry = D_80104D30, i = 0; i < 0x80; i++, cacheEntry++) {
        cacheEntry->key = MENU_KEY_NONE;
        cacheEntry->flags = 0;
        cacheEntry->data = NULL;
    }
    for (rowEntry = D_80105EA8, i = 0; i < 0x28; i++, rowEntry++) {
        rowEntry->key = MENU_KEY_NONE;
        rowEntry->flags = 0;
        rowEntry->data = NULL;
    }
    D_80106140 = func_800007D4(0x9620);
    D_80105B70 = func_800007D4(0x9360);
}
#else
void func_800DF1F0_ovl1(void) {
    Entry *e;
    s32 i;

    for (e = D_80104D30, i = 0; i < 0x80; i++, e++) {
        e->unk0 = -1;
        e->unkC = 0;
        e->unk4 = 0;
    }
    for (e = D_80105EA8, i = 0; i < 0x28; i++, e++) {
        e->unk0 = -1;
        e->unkC = 0;
        e->unk4 = 0;
    }
    D_80106140 = func_800007D4(0x9620);
    D_80105B70 = func_800007D4(0x9360);
}
#endif
