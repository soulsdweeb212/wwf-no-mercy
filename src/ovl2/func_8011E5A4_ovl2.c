#include "common.h"

typedef struct Ent {
    char pad0[0x2B8];
    s8 unk2B8;
} Ent;

extern s16 D_8015C8EC;

#ifdef TARGET_PC
/* PC: the type of func_8011E510_ovl2's definition, which reads the wrestler record in a0. */
void func_8011E510_ovl2(Ent *ent);
#else
void func_8011E510_ovl2();
#endif

/* func_8011E5A4_ovl2 - name: reloadWrestlerLooks(wrestler)
 *
 * Reloads the wrestler's looks (func_8011E510_ovl2) and, while D_8015C8EC is set, clears +0x2B8.
 *
 * Worth knowing:
 *   - The N64 calls func_8011E510_ovl2 without an argument; a0 still holds wrestler then.
 */
void func_8011E5A4_ovl2(Ent *ent) {
#ifdef TARGET_PC
    /* PC: the N64 call passes nothing, but a0 still holds ent, this function's own a0: no instruction before the jal
     * writes it (the delay slot only copies it to s0). */
    func_8011E510_ovl2(ent);
#else
    func_8011E510_ovl2();
#endif
    if (D_8015C8EC != 0) {
        ent->unk2B8 = 0;
    }
}
