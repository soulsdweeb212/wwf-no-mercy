#include "common.h"

void func_80009958(s32, s32, s32 *, s32);
void func_80009C94(s32, s32, s32);
void func_80003C94(s32 *, s32, void *, s32);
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
void func_80009934(s32 a0, u16 a1, s32 a2) {
    s32 sp10[0x100];
    func_80009958(a0, a1, sp10, a2);
}



