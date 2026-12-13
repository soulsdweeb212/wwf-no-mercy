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

s32 func_8000AE38(u32 a) {
    s32 r;
    if (a - 0x54 < 0x12) {
        r = a + 0xAAD;
    } else if (a - 1 < 0x53) {
        r = *D_80047124[a].p;
    } else {
        r = 0;
    }
    return r;
}

