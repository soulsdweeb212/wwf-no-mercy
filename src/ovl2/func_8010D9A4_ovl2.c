#include "common.h"

void func_800E1A54_ovl1(s32);
void func_800E1DA8_ovl1(s32, s32);
void func_800E215C_ovl1(f32, f32, f32, s32);
void func_800E5F64_ovl1(s32, f32 *);
#ifdef TARGET_PC
/* PC: func_8010D97C_ovl2 returns an s16 (its definition's type, read with lh); the PC widens it with its sign, as the
 * N64 does. */
s16 func_8010D97C_ovl2(s32 index);
#else
s32 func_8010D97C_ovl2(s32);
#endif
extern s32 D_80106138;
#ifndef TARGET_PC /* on PC, D_8012588E is the field unk2 of the rows of D_8012588C (port_decls.h's WrestlerAction) */
extern u16 D_8012588E[][2];
#endif
extern f32 D_80133C50;
extern f32 D_80133C54;
extern f32 D_80133C58;
extern s32 D_80133C60;
extern s32 D_80133C68;
extern s16 D_8015CCCC[4];

/* func_8010D9A4_ovl2 - name: aimCameraAtWrestlers()
 *
 * Points overlay 1's camera (func_800E215C_ovl1) at the middle of the wrestlers whose bits are set in D_80133C68,
 * each raised by its own height (func_8010D97C_ovl2), never below 0.
 *
 * Worth knowing:
 *   - func_8010D97C_ovl2 returns an s16 (lh); this file declares it as s32, which reads the same value.
 */
void func_8010D9A4_ovl2(void) {
    f32 v[3];
    f32 w[3];
    f32 m[4][4];
    f32 x;
    f32 y;
    f32 z;
    s32 n;
    s32 i;

    if (!(D_80133C68 & 0x100)) {
        func_800E1DA8_ovl1(0x37, D_80133C60);
        func_800E1A54_ovl1(1);
        D_80133C68 |= 0x100;
    }
    if (!(D_80133C68 & 0xF)) {
        D_80106138 = 0;
    } else {
        n = 0;
        x = y = z = 0.0f;
        for (i = 0; i < 4; i++) {
            if ((D_80133C68 >> i) & 1) {
#ifdef TARGET_PC
                /* PC: the N64 steps two u16 a row from D_8012588E, the field +0x02 of row 0 of D_8012588C: the PC reads
                 * that row's unk2. */
                func_800E5F64_ovl1((D_8012588C[D_8015CCCC[i]].unk2 & 0x8000) ? i : i | 4, v);
#else
                func_800E5F64_ovl1((D_8012588E[D_8015CCCC[i]][0] & 0x8000) ? i : i | 4, v);
#endif
                x -= v[0];
                z += v[2];
                y += v[1] + func_8010D97C_ovl2(D_8015CCCC[i]);
                n++;
            }
        }
        x /= n;
        y /= n;
        z /= n;
        if (y < 0.0f) {
            y = 0.0f;
        }
        D_80133C50 = x;
        D_80133C54 = y;
        D_80133C58 = z;
        func_800E215C_ovl1(x, y, z, 1);
        if (D_80106138 < 0x100) {
            D_80106138++;
        }
    }
}
