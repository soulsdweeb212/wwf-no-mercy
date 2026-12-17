#include "common.h"

typedef struct {
    u8 **items;
    u16 count;
    u16 pad;
} Tbl;

extern Tbl D_8003A4F8[];
extern u8 D_8003A59C[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 and func_800DF3BC_ovl1 */
extern s32 func_800DD740_ovl1(s32);
extern s32 func_800DF3BC_ovl1(s32, s32);
#endif

/* func_800DD6C4_ovl1 - name: getCharText(code, flags)
 *
 * func_800DF3BC_ovl1 of the character code's text; in C it returns nothing, but the slot stays in v0, where overlay 3
 * reads it.
 */
#ifdef TARGET_PC
/* PC: func_800DD740_ovl1 gives a character's text, an address, which menu_key_text makes a MenuKey. The N64 function
 * returns nothing, but func_800DF3BC_ovl1's result stays in v0 (nothing writes it after that jal), where a caller in
 * overlay 3 reads it: the PC returns it. */
void *func_800DD6C4_ovl1(s32 a, s32 b) {
    MenuKey text = menu_key_text(func_800DD740_ovl1(a));

    return func_800DF3BC_ovl1(text, b);
}
#else
void func_800DD6C4_ovl1(s32 a, s32 b) {
    func_800DF3BC_ovl1(func_800DD740_ovl1(a), b);
}
#endif
