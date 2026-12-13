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

#ifdef TARGET_PC
/* PC: a is the address that the string goes to, an s32 on the N64. */
void func_8000AFD4(void *a, s32 i) {
#else
void func_8000AFD4(s32 a, s32 i) {
#endif
    func_80007F94(a, D_80047EA4 + ((u16 *)D_80047EA4)[i]);
}



