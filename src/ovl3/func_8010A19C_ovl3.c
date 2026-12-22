#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8016B920 and 0x8015961C for variables of its own; overlay 3's are D_8016B920_ovl3 and
 * D_8015961C_ovl3 (pc_rules 3.9; port_decls.h says what the N64 reads there). Overlay 1's files name the overlay 3
 * variable D_8015832C_ovl3 (it lies where overlay 2 has memory of its own); overlay 3 uses the same name, so both
 * reach one variable. */
#define D_8016B920 D_8016B920_ovl3
#define D_8015961C D_8015961C_ovl3
#define D_8015832C D_8015832C_ovl3
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[0xC4];
    s32 unkC4;
} S8008F99C;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x24BD];
    s8 unk24BD;
} S800A1974;

extern Game D_800A9478;
extern S8008F99C D_8008F99C;
extern u16 D_800A4038[];
extern s8 D_800A8958[];
/* addresses as in the ROM; what these two tables are is not known */
extern u16 D_8016B920[];
extern s8 D_8015961C[];
extern S800AA050 D_800AA050;
extern S800A945C D_800A945C;
extern S800A1974 D_800A1974;
extern s16 D_8015832C;
void func_800E665C_ovl1(s32, u16, s32, u16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_80138360_ovl3(void);
s32 func_80139A44_ovl3(s32);
void func_8012D2EC_ovl3(s32);

s32 func_8010A19C_ovl3(void) {
    s32 n = D_8008F99C.unkC4;
    s32 r;

    if (D_800A9478.unk104 & 2) {
        s32 id = D_800AA050.unk34;

        func_800E665C_ovl1(id, D_800A4038[n * 2 + 1], D_800A8958[n * 4 + 3], D_800A4038[n * 2 + 3], D_800A8958[n * 4 + 7]);
    } else if (D_800A9478.unk104 & 0x200) {
        func_800E665C_ovl1(D_800AA050.unk34, D_8016B920[n], D_8015961C[n * 2 + 1], 0, 0);
    } else {
        func_800E665C_ovl1(D_800AA050.unk34, D_800A4038[n * 2 + 1], D_800A8958[n * 4 + 3], 0, 0);
    }
    D_800AA050.unk34 = -1;
    if (func_801091F0_ovl3() == 2) {
        r = func_80139A44_ovl3(func_80138360_ovl3());
        D_8015832C = 0;
    } else {
        S800A945C *q = &D_800A945C;

        func_8012D2EC_ovl3(q->unk4);
        r = q->unk4;
        D_8015832C = 0;
        D_800A1974.unk24BD = -r;
        q->unk5 = q->unk4 - 2;
    }
    return r;
}
