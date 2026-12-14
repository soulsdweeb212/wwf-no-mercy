#include "common.h"

typedef struct { s32 v; u8 pad[0xB0]; } E14;
#ifdef TARGET_PC
/* PC: D_8016AE14 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE14 ((E14 *)(D_8016AE10 + 0x4))
#else
extern E14 D_8016AE14[];
#endif
extern u8 D_8014E0D8[][5];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80017780 */
void func_80017780(s16, u8);
#endif
u8 func_801445F8(u32 a, s32 b, s32 c);

extern s8 D_8014E0AC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80144098 */
s32 func_80144098(void *, s32);
#endif
void func_80144260(u8 *a);

typedef struct { s32 a, b, c; u8 pad[0x4A]; s16 h56; u8 pad2[0x28]; u8 f80; u8 p81[5]; s16 h86; } S;
typedef struct { u8 pad[0x14]; s32 v; } T;
extern S *D_8015A6F0;
extern T *D_80159618;
void func_800FD0F0(s32 a, s16 b) {
    D_8015A6F0->a = a;
    D_8015A6F0->h86 = b;
    D_8015A6F0->b = 0;
    D_8015A6F0->c = 0;
    D_8015A6F0->h56 = D_80159618->v;
    D_8015A6F0->f80 &= 0xFC;
}
