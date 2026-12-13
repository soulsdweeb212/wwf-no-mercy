/* func_8000AE78: turns a wrestler's id (a) into his row. Suggested name: wrestlerRow(id).
 *
 *     an id of the form 0xBnn:  a - 0xAAD  (0xB01 gives 0x54)
 *     else:                     the i of 0 to 0x53 whose D_80047124[i] starts with the id, or 0 when none does
 *
 * func_8000B4B8 and func_8000B560 take the row. That the id is a wrestler's is inferred from func_8000BAD8, which
 * builds a wrestler's record for a match from an id and a costume. */
#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 */
extern void func_80007F94(s32, u8 *);
#endif
extern u8 *D_80047EA4;
extern u8 D_800477E8[];
extern u8 D_800477E4[];
#ifdef TARGET_PC
/* PC: a row of D_80047124 is four addresses (func_8000B834.c), so the three words after the first are pointers too.
 * */
typedef struct { u16 *p, *pad[3]; } E80047124;
#else
typedef struct { u16 *p; s32 pad[3]; } E80047124;
#endif
extern E80047124 D_80047124[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78();
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AFD4 */
void func_8000AFD4(s32 a, s32 i);
#endif

s32 func_8000AF68(void);

s32 func_8000AF08(void);

s32 func_8000AE78(s32 a) {
    s32 i;
    if ((a & 0xF00) == 0xB00) {
        return a - 0xAAD;
    }
    for (i = 0; i < 0x54; i++) {
        if (*D_80047124[i].p == a) return i;
    }
    return 0;
}
