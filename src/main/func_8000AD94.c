#include "common.h"

typedef struct { u16 *p; s32 a, b, c; } E38;
extern E38 D_80047124[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047E90 */
extern s32 D_80047E90;
#endif
extern u8 D_80097FE1[];
#ifndef TARGET_PC /* on PC, port_decls.h declares these (func_8000ABC8 takes the record's address as a pointer) */
extern s32 func_8000B5E8();
extern s32 func_8000ABC8(s32, s32, s32);
extern s32 func_8000A690();
extern s32 func_8000A958();
#endif
extern u8 func_8000A9A8(s32);

/* func_8000AD94 - name: wrestlerMoveValue(id, which)
 *
 * Value which of wrestler id's move values: unpackWrestlerMoves (func_8000ABC8) of his 216-byte record
 * (func_8000B5E8) with wantValue 1.
 *
 * Worth knowing:
 *   - Its C passes func_8000B5E8 no argument: id reaches it unchanged in a0.
 *   - Declared void: func_8000ABC8's result is left in v0, where the callers (overlays 1, 2 and 3) read it.
 */
#ifdef TARGET_PC
/* PC: the N64 function calls func_8000B5E8 with no arguments: its caller's a0, an id, reaches it unchanged (no
 * instruction before the jal writes a0). The record that func_8000B5E8 returns is an address, an s32 on the N64.
 * func_8000ABC8's result stays in v0 (nothing writes it after that jal), where the callers read it: the PC returns
 * it. */
s32 func_8000AD94(s32 a, s32 b) {
    u8 *record = func_8000B5E8(a);

    return func_8000ABC8(record, 1, b);
}
#else
void func_8000AD94(s32 a, s32 b) {
    func_8000ABC8(func_8000B5E8(), 1, b);
}



#endif
