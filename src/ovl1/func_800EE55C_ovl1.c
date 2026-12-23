#include "common.h"

typedef struct {
    u8 pad0[0xF8];
#ifdef TARGET_PC
    /* PC: RunRecord's four RunWrestlerState rows (port_decls.h); the N64 text's [1] is indexed past its end */
    u8 unkF8[4][8];
#else
    u8 unkF8[1][8];
#endif
} Unk80097EC0;

typedef struct {
    u8 pad0[0x70];
#ifdef TARGET_PC
    /* PC: one for each of the four wrestlers; the N64 text's [1] is indexed past its end, which a sanitizer stops */
    s32 unk70[4];
#else
    s32 unk70[1];
#endif
} Unk800A5FB8;

void bcopy(void *, void *, s32);
extern Unk80097EC0 D_80097EC0;
extern s32 D_800A4038[];
extern Unk800A5FB8 D_800A5FB8;
extern s32 D_800A8958[];

void func_800EE55C_ovl1(s32 arg0, s32 arg1) {
    u8 sp10[8];
    s32 t;

    t = D_800A4038[arg0];
    D_800A4038[arg0] = D_800A4038[arg1];
    D_800A4038[arg1] = t;
    t = D_800A8958[arg0];
    D_800A8958[arg0] = D_800A8958[arg1];
    D_800A8958[arg1] = t;
    t = D_800A5FB8.unk70[arg0];
    D_800A5FB8.unk70[arg0] = D_800A5FB8.unk70[arg1];
    D_800A5FB8.unk70[arg1] = t;
    bcopy(D_80097EC0.unkF8[arg0], sp10, 8);
    bcopy(D_80097EC0.unkF8[arg1], D_80097EC0.unkF8[arg0], 8);
    bcopy(sp10, D_80097EC0.unkF8[arg1], 8);
}
