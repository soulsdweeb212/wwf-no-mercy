#include "common.h"

typedef struct Ent {
    char pad0[0x2B8];
    s8 unk2B8;
} Ent;

extern s16 D_8015C8EC;

void func_8011E510_ovl2();

/* func_8011E5A4_ovl2 - name: reloadWrestlerLooks(wrestler)
 *
 * Reloads the wrestler's looks (func_8011E510_ovl2) and, while D_8015C8EC is set, clears +0x2B8.
 *
 * Worth knowing:
 *   - The N64 calls func_8011E510_ovl2 without an argument; a0 still holds wrestler then.
 */
void func_8011E5A4_ovl2(Ent *ent) {
    func_8011E510_ovl2();
    if (D_8015C8EC != 0) {
        ent->unk2B8 = 0;
    }
}
