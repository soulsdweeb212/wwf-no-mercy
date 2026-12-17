#include "common.h"

#ifdef TARGET_PC
/* PC: the type of func_80009958's definition (port_decls.h declares func_80003C94; func_80009C94 is not called). */
u32 func_80009958(u8 *arg0, u16 arg1, s32 *arg2, s32 arg3);
#else
void func_80009958(s32, s32, s32 *, s32);
void func_80009C94(s32, s32, s32);
void func_80003C94(s32 *, s32, void *, s32);
#endif
extern u8 D_80069662;
extern u16 D_80045980[];
extern u8 D_80065E60[];

/* func_80009934 - name: textMeasure(text, flags, count)
 *
 * Lays a text out into a scratch table of count words (func_80009958) and returns the last line's width and height
 * (low 16 bits the width, the rest the last character's advance; inferred).
 *
 * Worth knowing:
 *   - In C it returns nothing; func_80009958's result stays in v0 for the callers.
 */
#ifdef TARGET_PC
/* PC: a0 is the text's address, an s32 on the N64. The N64 function returns nothing, but func_80009958's result stays
 * in v0 (nothing writes it after that jal), where its callers read it: the PC returns it. */
u32 func_80009934(u8 *a0, u16 a1, s32 a2) {
    s32 scratch[0x100]; /* func_80009958's table of words (sp10 on the N64) */

    return func_80009958(a0, a1, scratch, a2);
}
#else
void func_80009934(s32 a0, u16 a1, s32 a2) {
    s32 sp10[0x100];
    func_80009958(a0, a1, sp10, a2);
}



#endif
