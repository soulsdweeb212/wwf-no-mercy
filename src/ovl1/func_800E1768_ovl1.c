#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80104D30 */
extern Entry D_80104D30[];
#endif

/* func_800E1768_ovl1 - name: menuCacheCount(countNoData)
 *
 * With countNoData 0, the number of free cache entries (key -1); otherwise the number whose data is 0 (free, or
 * claimed and not loaded yet).
 */
#ifdef TARGET_PC
/* PC: the cache's entries are port_decls.h's MenuCacheEntry. */
s32 func_800E1768_ovl1(s32 countNoData) {
    MenuCacheEntry *e = D_80104D30;
    s32 free = 0;
    s32 zero = 0;
    s32 i;
    s32 ret;

    for (i = 0; i < 0x80; i++, e++) {
        if (e->key == MENU_KEY_NONE) {
            free++;
        }
        if (e->data == NULL) {
            zero++;
        }
    }
    ret = zero;
    if (countNoData == 0) {
        ret = free;
    }
    return ret;
}
#else
s32 func_800E1768_ovl1(s32 arg0) {
    Entry *e = D_80104D30;
    s32 free = 0;
    s32 zero = 0;
    s32 i;
    s32 ret;

    for (i = 0; i < 0x80; i++, e++) {
        if (e->unk0 == -1) {
            free++;
        }
        if (e->unk4 == 0) {
            zero++;
        }
    }
    ret = zero;
    if (arg0 == 0) {
        ret = free;
    }
    return ret;
}
#endif
