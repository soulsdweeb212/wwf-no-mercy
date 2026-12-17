#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C, func_800DF570_ovl1, D_80104D30, D_80105B70 and D_80106140 */
void func_8000093C(s32);
void func_800DF570_ovl1(Entry *);
extern Entry D_80104D30[];
extern s32 D_80105B70;
extern s32 D_80106140;
#endif

/* func_800DF608_ovl1 - name: menuCacheFreeAll(freeBlocks)
 *
 * Frees every used cache entry; with freeBlocks set, also frees the two blocks of the second and third tables.
 */
#ifdef TARGET_PC
/* PC: the cache's entries are port_decls.h's MenuCacheEntry, and the two blocks are pointers (s32 on the N64). */
void func_800DF608_ovl1(s32 freeBlocks) {
    MenuCacheEntry *e;
    s32 i;

    for (i = 0, e = D_80104D30; i < 0x80; i++, e++) {
        if (e->key != MENU_KEY_NONE) {
            func_800DF570_ovl1(e);
        }
    }
    if (freeBlocks != 0) {
        func_8000093C(D_80106140);
        func_8000093C(D_80105B70);
    }
}
#else
void func_800DF608_ovl1(s32 arg0) {
    Entry *e;
    s32 i;

    for (i = 0, e = D_80104D30; i < 0x80; i++, e++) {
        if (e->unk0 != -1) {
            func_800DF570_ovl1(e);
        }
    }
    if (arg0 != 0) {
        func_8000093C(D_80106140);
        func_8000093C(D_80105B70);
    }
}
#endif
