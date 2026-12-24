#include "common.h"

s32 func_8010AE24_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A830 */
void func_8000A830(s32, s32);
#endif
extern s32 D_800A8958[];

/* func_8010AE4C_ovl3 - name: entrantText(index)
 *
 * The text that func_8000A830 finds for entrant index: D_800A4038[index] (func_8010AE24_ovl3) and D_800A8958[index].
 *
 * Worth knowing:
 *   - Defined void; its callers read the text's address in v0, where func_8000A830 left it.
 */
#ifdef TARGET_PC
/* PC: the N64 function is void and leaves func_8000A830's result, the text's address, in v0, where its callers read
 * it; the PC returns it (port_decls.h). */
u8 *func_8010AE4C_ovl3(s32 index) {
    s32 wrestler = func_8010AE24_ovl3(index);
    u8 *text = func_8000A830(wrestler, D_800A8958[index]);
    return text;
}
#else
void func_8010AE4C_ovl3(s32 i) {
    func_8000A830(func_8010AE24_ovl3(i), D_800A8958[i]);
}
#endif
