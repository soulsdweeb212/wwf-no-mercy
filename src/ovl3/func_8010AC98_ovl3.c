#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 function is void and calls func_8010ADC4_ovl3 with no argument: its own a0 (index) reaches it
 * unchanged (the jal's delay slot only copies a0 to s0). It leaves func_8000A830's result, the text's address, in v0,
 * where its callers read it. The PC passes index on and returns that address (port_decls.h). */
s32 func_8010ADC4_ovl3(u32 index);
s32 func_8010ADF4_ovl3(u32 index);

u8 *func_8010AC98_ovl3(s32 index) {
    s32 wrestler = func_8010ADC4_ovl3(index);
    s32 costume = func_8010ADF4_ovl3(index) & 3;
    u8 *text = func_8000A830(wrestler, costume);
    return text;
}
#else
s32 func_8000A830(s32, s32);
s32 func_8010ADC4_ovl3();
s32 func_8010ADF4_ovl3(s32);

/* func_8010AC98_ovl3 - name: slotWrestlerText(index)
 *
 * The text that func_8000A830 finds for the wrestler of match slot index and his costume (the low two bits of the
 * slot's +2), inferred: his name.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *
 * Worth knowing:
 *   - The C defines it void and calls func_8010ADC4_ovl3 with no argument: index, still in a0, is its argument. The
 *     text's address stays in v0, where func_8010AD64_ovl3's callers read it.
 */
void func_8010AC98_ovl3(s32 arg0) {
    s32 id;

    id = func_8010ADC4_ovl3();
    func_8000A830(id, func_8010ADF4_ovl3(arg0) & 3);
}
#endif
