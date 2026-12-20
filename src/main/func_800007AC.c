#include "common.h"

typedef struct { s32 a, b, c, d; } Q;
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
