#include "common.h"

typedef struct {
    u8 pad0[0x38];
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
} S800BD4D0;

typedef struct {
    u8 pad0[0xD];
    u8 unkD;
} S800A10E4;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} S800A93C8;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10CC;

typedef struct {
    u8 pad0[0x6C];
    s32 unk6C;
} S800A9358;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 and func_80144FE0_ovl3 */
s32 func_801091F0_ovl3(void);
s32 func_80144FE0_ovl3(s32);
#endif
extern s32 D_80097EC0;
extern S800AA050 D_800AA050;
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A0 (+0xD0) is a variable of its own. */
extern u8 D_800BD5A0;
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern S800A10E4 D_800A10E4;
extern Career D_80158170[];
#ifdef TARGET_PC
/* PC: the s32s at D_800A93C8 + 0x50, D_800A10CC + 8 and D_800A9358 + 0x6C are the variables D_800A9418, D_800A10D4
 * and D_800A93C4 (as func_800E91A0_ovl1). */
extern s32 D_800A9418;
extern s32 D_800A10D4;
extern s32 D_800A93C4;
#else
extern S800A93C8 D_800A93C8;
extern S800A10CC D_800A10CC;
extern S800A9358 D_800A9358;
#endif

/* func_80139D24_ovl3 - name: startMatchScreen(a, b, side)
 *
 * In game mode 2 copies a row's +0x2C of D_80158170 to D_800A10E4 +0xD and D_800BD4D0 +0xD0; clears D_80097EC0,
 * stores a, b and side in D_800A93C8 +0x50, D_800A10CC +0x8 and D_800A9358 +0x6C, and returns
 * func_80144FE0_ovl3(0x23).
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
s32 func_80139D24_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    if (func_801091F0_ovl3() == 2) {
#ifdef TARGET_PC
        /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
        D_800A10E4.unkD = D_800BD5A0 = D_80158170[D_800AA050.unk38].unk2C;
#else
        D_800A10E4.unkD = D_800BD4D0.unkD0 = D_80158170[D_800AA050.unk38].unk2C;
#endif
    }
    D_80097EC0 = 0;
#ifdef TARGET_PC
    /* PC: variables of their own (see above) */
    D_800A9418 = arg0;
    D_800A10D4 = arg1;
    D_800A93C4 = arg2;
#else
    D_800A93C8.unk50 = arg0;
    D_800A10CC.unk8 = arg1;
    D_800A9358.unk6C = arg2;
#endif
    return func_80144FE0_ovl3(0x23);
}
