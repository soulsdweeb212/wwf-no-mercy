#include "common.h"

typedef struct { char p0[0x3E]; s16 f3E; char p1[0xC]; s16 f4C; s16 f4E; } T;
extern T *D_8015A6F0;
s32 func_80102360(s32 a0) {
    s32 a2 = 100;
    if (a0 == 1) a2 = 200;
    if (a0 == 2) a2 = 300;
    return (D_8015A6F0->f3E / 2 + a2 - (D_8015A6F0->f4E / 4 + D_8015A6F0->f4C)) / 2;
}
typedef struct { char p[0xEE]; u8 fEE; } U;
extern U *D_8016B8E8, *D_80159618;
s32 func_8012E040(s32);
typedef struct { char p[0x10C]; s32 f10C; } V;
extern V *D_8016B8E8x;
extern s8 D_80145EA0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1CC */
s8 func_8012E1CC(s32);
#endif
void func_80101EF0(s32 *);
s32 func_8012DFF4();
extern u32 D_80097EC0;
extern char *D_8016B92C;
extern f64 D_8014FF90;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
