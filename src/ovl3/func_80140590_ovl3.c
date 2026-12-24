#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif
#ifdef TARGET_PC
/* PC: D_8015A932 is no variable of its own: it is +0xA of screen 31 of the menus' screens D_80158360 (port_decls.h),
 * which overlay 1's files name D_8015A932_ovl3. */
#define D_8015A932 (D_80158360[31].unkA)
#endif

typedef struct {
    s16 unk0;
    u8 pad2[0xC - 2];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[0x32];
} Game;

extern Game D_800A9478;
#ifndef TARGET_PC /* on PC, a macro above */
extern u16 D_8015A932;
#endif
#ifdef TARGET_PC
/* PC: returns func_8013702C_ovl3's answer. The N64 version is declared void, and its last call leaves that answer in
 * v0, which its callers read (port_decls.h declares this function). */
s32 func_8013702C_ovl3(s32 arg0);

s32 func_80140590_ovl3(void) {
    s32 answer = func_8013702C_ovl3(D_800A9478.unk128[D_8015A932].unk0);
    return answer;
}
#else
void func_8013702C_ovl3(s32);

/* func_80140590_ovl3 - name: currentSlotWrestlerState()
 *
 * Asks func_8013702C_ovl3 about the wrestler of the current match slot (the s16 at +0x00 of row D_8015A932 of
 * D_800A9478's slots, +0x128, 0xC bytes a row) and returns its answer: -1 when D_8015B80C is 4, else
 * func_8000AFC4's.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *
 * Worth knowing:
 *   - The C defines it void: the answer is what its last call leaves in v0 (nothing writes v0 after the jal), and
 *     eight callers in overlay 3 test it.
 */
void func_80140590_ovl3(void) {
    func_8013702C_ovl3(D_800A9478.unk128[D_8015A932].unk0);
}
#endif
