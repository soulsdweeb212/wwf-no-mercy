#include "common.h"

extern s16 D_80070D02[];
extern s32 func_800120DC(s16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CA18 and func_80013F48 */
extern s32 func_8000CA18(s32, s16, s16);
void func_80013F48(s16 a, s16 b);
#endif
#ifdef TARGET_PC
/* PC: a is the address of a model part, an s32 on the N64. */
void func_80013FD4(void *a, s16 b, s16 c) { func_8000CA18(a, b, c); }
#else
void func_80013FD4(s32 a, s16 b, s16 c) { func_8000CA18(a, b, c); }
#endif
