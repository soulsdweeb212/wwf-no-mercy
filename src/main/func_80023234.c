#include "common.h"

extern s32 D_80084620[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80084000 */
extern u8 D_80084000[];
#endif
extern u8 D_8005288C[];
extern u8 D_800528BC[];
s16 func_8000214C(void *, void *);
void func_80022098(void *);
void func_80001684(void *, s16);

typedef struct { u8 p0[0xC]; s32 f0c; void *f10; s32 *f14; } T;

s32 func_80023234(s32 i) {
    return D_80084620[i & 3];
}



