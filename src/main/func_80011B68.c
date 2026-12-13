#include "common.h"

extern s16 D_80069F24;
extern s16 D_80069F26;
extern s32 D_80047FF4;
extern void *D_8006A220;
extern u8 *D_8006A224;
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
extern s32 func_8000062C(s32, void *, s32);
extern void *func_800007D4(s32);
extern s32 func_8000093C(void *);
extern s32 func_80003BD0(s32 *, s32);
extern s32 func_80003C94(s32 *, s32, void *);
#endif

s16 func_8001195C(s16 a);

void func_800119A4(void);

u8 func_80011AE8(s16 a);

void func_80011B68(void) {
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor, which the N64 callers give a buffer for in a0. */
    ResDesc a;

    func_80003BD0(&a, 0x2BF);
    D_8006A224 = func_800007D4(a.size);
    func_80003C94(0x2BF, D_8006A224);
#else
    s32 a[4];
    s32 b[4];
    func_80003BD0(a, 0x2BF);
    D_8006A224 = func_800007D4(a[2]);
    func_80003C94(b, 0x2BF, D_8006A224);
#endif
}
