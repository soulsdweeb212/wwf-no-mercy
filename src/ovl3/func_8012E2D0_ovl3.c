#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E218_ovl3 */
s32 func_8012E218_ovl3();
#endif
extern s32 D_8015B80C;

/* func_8012E2D0_ovl3 - name: chooseSlotRow(row)
 *
 * Copies row row of D_8014FA0E to the match slots (setSlotTeams, func_8012E218_ovl3) and sets D_8015B80C to 0.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *   entry        one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *                hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - The N64 C takes no parameter: row reaches func_8012E218_ovl3 unchanged in a0. Its callers
 *     (func_8010CE74_ovl3, func_8010DAF8_ovl3, func_80110788_ovl3) load a menu entry's +0x60 into a0 just before the
 *     call.
 */
#ifdef TARGET_PC
/* PC: the N64 version takes no parameter and passes the a0 its callers set (a menu entry's +0x60) on to
 * func_8012E218_ovl3 unchanged (asm: no write of a0 before the jal). The PC version takes it and passes it. */
void func_8012E2D0_ovl3(s32 row) {
    func_8012E218_ovl3(row);
    D_8015B80C = 0;
}
#else
void func_8012E2D0_ovl3(void) {
    func_8012E218_ovl3();
    D_8015B80C = 0;
}
#endif
