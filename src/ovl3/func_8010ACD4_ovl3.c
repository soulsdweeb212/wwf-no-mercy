#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 function is void and calls func_8010ADC4_ovl3 with no argument: its own a0 (index) reaches it
 * unchanged (the jal's delay slot only copies a0 to s0). It leaves func_8000A888's result, the text's address, in v0,
 * where its callers read it. The PC passes index on and returns that address (port_decls.h). */
s32 func_8010ADC4_ovl3(u32 index);
s32 func_8010ADF4_ovl3(u32 index);

u8 *func_8010ACD4_ovl3(s32 index) {
    s32 wrestler = func_8010ADC4_ovl3(index);
    s32 costume = func_8010ADF4_ovl3(index) & 3;
    u8 *text = func_8000A888(wrestler, costume);
    return text;
}
#else
s32 func_8000A888(s32, s32);
s32 func_8010ADC4_ovl3();
s32 func_8010ADF4_ovl3(s32);

/* func_8010ACD4_ovl3 - name: slotWrestlerText2(index)
 *
 * The same as func_8010AC98_ovl3 with func_8000A888's text (+0xF1 of the wrestler's record where func_8000A830's is
 * +0xDC; inferred: another of his names).
 *
 * Worth knowing:
 *   - Defined void, as func_8010AC98_ovl3: index reaches its callee unchanged in a0, and the callers read the text's
 *     address in v0.
 */
void func_8010ACD4_ovl3(s32 arg0) {
    s32 id;

    id = func_8010ADC4_ovl3();
    func_8000A888(id, func_8010ADF4_ovl3(arg0) & 3);
}
#endif
