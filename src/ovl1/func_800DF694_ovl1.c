#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;
void func_8000A280(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF570_ovl1 */
void func_800DF570_ovl1(Entry *);
#endif
extern s32 D_80045978;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80104D30 */
extern Entry D_80104D30[];
#endif

/* func_800DF694_ovl1 - name: menuCacheAge()
 *
 * Once a frame (inferred): counts one use less on every used entry, keeps the count at 2 or below, and frees an entry
 * that falls below 0 (unused for three frames). Also clears D_80045978, the bytes of texts drawn this frame, and
 * calls func_8000A280.
 */
#ifdef TARGET_PC
/* PC: the cache's entries are port_decls.h's MenuCacheEntry. */
void func_800DF694_ovl1(void) {
    MenuCacheEntry *e;
    s32 i;

    D_80045978 = 0;
    for (i = 0, e = D_80104D30; i < 0x80; i++, e++) {
        if (e->key != MENU_KEY_NONE) {
            e->uses--;
            if (e->uses >= 3) {
                e->uses = 2;
            }
            if (e->uses < 0) {
                func_800DF570_ovl1(e);
            }
        }
    }
    func_8000A280();
}
#else
void func_800DF694_ovl1(void) {
    Entry *e;
    s32 i;

    D_80045978 = 0;
    for (i = 0, e = D_80104D30; i < 0x80; i++, e++) {
        if (e->unk0 != -1) {
            e->unk8--;
            if (e->unk8 >= 3) {
                e->unk8 = 2;
            }
            if (e->unk8 < 0) {
                func_800DF570_ovl1(e);
            }
        }
    }
    func_8000A280();
}
#endif
