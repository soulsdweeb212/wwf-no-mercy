#include "common.h"

typedef struct { u16 *p; s32 a, b, c; } E38;
extern E38 D_80047124[];
extern s32 D_80047E90;
extern u8 D_80097FE1[];
extern s32 func_8000B5E8();
extern s32 func_8000ABC8(s32, s32, s32);
extern s32 func_8000A690();
extern s32 func_8000A958();
extern u8 func_8000A9A8(s32);

void func_8000AD94(s32 a, s32 b);

/* func_8000ADC8 - name: wrestlerMoveEntry(id, which)
 *
 * unpackWrestlerMoves (func_8000ABC8) of wrestler id's 216-byte record (func_8000B5E8) with wantValue 0: builds
 * overlay 1's move tables for him and gives entry which of D_80105818.
 *
 * Worth knowing:
 *   - Its C passes func_8000B5E8 no argument: id reaches it unchanged in a0.
 *   - Declared void: func_8000ABC8's result is left in v0, where overlay 2's callers read it.
 */
void func_8000ADC8(s32 a, s32 b) {
    func_8000ABC8(func_8000B5E8(), 0, b);
}


