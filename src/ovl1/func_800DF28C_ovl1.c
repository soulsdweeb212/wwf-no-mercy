#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry;
extern Entry D_80104D30[];

/* func_800DF28C_ovl1 - name: menuCacheFind(key)
 *
 * Returns the cache entry whose key is key, or NULL. Called with -1, it finds a free entry.
 */
Entry *func_800DF28C_ovl1(s32 arg0) {
    Entry *e;
    s32 i;

    for (i = 0, e = D_80104D30; i < 0x80; i++, e++) {
        if (e->unk0 == arg0) {
            break;
        }
    }
    if (i == 0x80) {
        return NULL;
    }
    return e;
}
