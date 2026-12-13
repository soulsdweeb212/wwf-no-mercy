#include "common.h"

#ifdef TARGET_PC
/* PC: a row of D_80047124 is four addresses (func_8000B834.c), so the three words after the first are pointers too.
 * */
typedef struct { u16 *p, *a, *b, *c; } E38;
#else
typedef struct { u16 *p; s32 a, b, c; } E38;
#endif
extern E38 D_80047124[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047E90 */
extern s32 D_80047E90;
#endif
extern u8 D_80097FE1[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A690 and func_8000A958 */
extern s32 func_8000A690();
extern s32 func_8000A958();
#endif
extern s32 func_8000A9A8(s32);

s32 func_8000AE38(u32 a);

#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 reach func_8000A958 and func_8000A690 unchanged,
 * as their two arguments (no instruction before either jal writes a0 or a1). The PC takes them and passes them on.
 * D_80097FE1 is the address of D_80097FE0 + 1, inside the same records of 0x114 bytes. */
extern u8 D_80097FE0[];

s32 func_8000AA24(s32 a, s32 b) {
    if (D_80047E90 != NULL) {
        return func_8000A9A8(func_8000A958(a, b));
    }
    return D_80097FE0[1 + func_8000A690(a, b) * 0x114];
}
#else
s32 func_8000AA24(void) {
    if (D_80047E90 != 0) {
        return func_8000A9A8(func_8000A958());
    }
    return D_80097FE1[func_8000A690() * 0x114];
}
#endif
