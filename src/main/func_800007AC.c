#include "common.h"

typedef struct { s32 a, b, c, d; } Q;
#ifdef TARGET_PC
/* PC: the entries of the two overlays that slot 1 at 0x800D9960 can hold, with their definitions' types: overlay 1's
 * (src/ovl1/func_800D9960_ovl1.c) and overlay 4's (src/ovl4/func_800D9960.c). Both return nothing. */
void func_800D9960_ovl1(void);
void func_800D9960(void);
void func_800007AC(Q q) {
    /* PC: the N64 calls 0x800D9960, the first function of whichever overlay is loaded in slot 1. The PC asks which one
     * that is and calls its entry by name (pc_rules.md 3.14). */
    s32 loaded = port_loaded_overlay(PORT_SLOT_1);
    switch (loaded) {
    case 1:
        func_800D9960_ovl1();
        break;
    case 4:
        func_800D9960();
        break;
    default:
        port_fatal("func_800007AC: overlay %d in slot 1 has no entry at 0x800D9960", loaded);
    }
}
#else
s32 func_800D9960();
/* func_800007AC - name: runLoadedOverlay(row)
 *
 * Runs the overlay that the main loop has just loaded (func_80026888 calls it right after func_8000073C): calls the
 * function at 0x800D9960, the first address of slot 1, and returns when that overlay is done. While overlay 2, 3 or 5
 * is loaded beside overlay 1, that is overlay 1's entry func_800D9960_ovl1, which runs the second slot's overlay
 * through its three entries (func_800DA0B0_ovl1, func_800DA26C_ovl1, func_800DAAE8_ovl1); after the match is loaded
 * over overlay 1, it is overlay 4's entry func_800D9960.
 *
 * Terms:
 *   row     the overlay's row of the overlay table (D_80052DC4, D_80052DE8, D_80052E30 or D_80052E0C), which the
 *           main loop also hands to func_8000073C. It is not read here.
 *   slot 1  the memory from 0x800D9960 that overlay 1 and overlay 4 are loaded into.
 *
 * Worth knowing:
 *   - The C declares the row as four words; the main loop passes the whole row of nine by value, of which the first
 *     four arrive in a0 to a3. The function only stores them on its stack (inferred: unused, as the C says).
 */
void func_800007AC(Q q) {
    func_800D9960();
}
#endif
