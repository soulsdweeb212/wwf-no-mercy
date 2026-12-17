#include "common.h"

typedef struct Entry {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    s32 unkC;
} Entry;

void func_8000093C(void *);
void func_8000A1BC(void *);

/* func_800DF570_ovl1 - name: menuCacheFree(entry)
 *
 * Frees a cache entry: a resource's bytes go back to the heap (unless it was never loaded), a text's slot to the text
 * table (func_8000A1BC). The entry becomes free (key -1).
 */
void func_800DF570_ovl1(Entry *entry) {
    if (entry->unk0 >= 0) {
        if (!(entry->unkC & 1)) {
            func_8000093C(entry->unk4);
        }
    } else {
        func_8000A1BC(entry->unk4);
    }
    entry->unk0 = -1;
    entry->unkC = 0;
    entry->unk4 = 0;
}
