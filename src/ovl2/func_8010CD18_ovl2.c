#include "common.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80125988;

#ifdef TARGET_PC
/* PC: the names below are places inside larger objects, the only variables there (docs/port.md, "Names inside other
 * objects"): D_80097FBE[k * 8] is byte 6 of entry k of the run record's RunWrestlerState entries at +0xF8
 * (port_decls.h, RunRecord), and D_8009FDF1 is the byte at +5 of D_8009FDEC. */
extern RunRecord D_80097EC0;
extern u8 D_8009FDEC[];
#define D_8009FDF1 D_8009FDEC[5]
#else
extern s32 D_80097EC0;
extern u8 D_80097FBE[];
extern u8 D_8009FDF1;
#endif
extern s32 D_800A10D4;
#ifndef TARGET_PC /* on PC, D_800A10EC is the s32 at +8 of D_800A10E4 (group B's decision) */
extern s32 D_800A10EC;
#else
extern s32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
#endif
extern s32 D_800A4038[];
#ifndef TARGET_PC /* on PC, D_800A6028 is the four s32 at +0x70 of D_800A5FB8 (group B's decision) */
extern s32 D_800A6028[];
#else
extern s32 D_800A5FB8[];
#define D_800A6028 (&D_800A5FB8[0x70 / 4])
#endif
extern s32 D_800A93C4;
extern s16 D_80125988[];
extern s16 D_80133C40;
extern s16 D_80133C88;
extern s16 D_80133C9E;

s32 func_8010CD18_ovl2(void) {
    s32 k;
    s32 i;

#ifdef TARGET_PC
    /* PC: the game mode's flags, +0 of the run record. */
    if (D_80097EC0.unk0 & 0x14000) {
#else
    if (D_80097EC0 & 0x14000) {
#endif
        return 0;
    }
    if (D_8009FDF1 >= 10) {
        return 0;
    }
    if (D_800A10EC & 1) {
        k = 0;
    } else if (D_800A10EC & 2) {
        k = 1;
    } else if (D_800A10EC & 4) {
        k = 2;
    } else if (D_800A10EC & 8) {
        k = 4;
    } else {
        return 0;
    }
    if (D_800A6028[k] != 0) {
        for (i = 0; i < 6; i++) {
            if (D_80125988[i * 3] == D_800A4038[k]) {
                break;
            }
        }
        if (i < 6) {
            D_800A93C4 = k;
            D_800A10D4 = 0;
            D_80133C40 = D_80125988[i * 3 + 1];
            D_80133C88 = D_80125988[i * 3 + 2];
#ifdef TARGET_PC
            /* PC: byte 6 of the run record's wrestler entry k (see above). */
            D_80133C9E = D_80097EC0.unkF8[k].unk0[6];
#else
            D_80133C9E = D_80097FBE[k * 8];
#endif
            return 0x2D;
        }
    }
    return 0;
}
