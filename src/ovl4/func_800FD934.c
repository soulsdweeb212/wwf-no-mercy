#include "common.h"

typedef struct { s32 key; u16 val; } E;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(void *, void *);
#endif
s32 func_8012DFF4();
extern u16 D_8014D258[];
extern s32 D_80159674;
extern s32 D_8016B9C0;
extern f64 D_8014FC10;
extern f64 D_8014FC18;

u16 func_800FD934(void) {
    return D_8014D258[func_8012E1E4(&D_80159674, &D_8016B9C0)];
}


