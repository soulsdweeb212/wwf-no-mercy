#include "common.h"

#ifdef TARGET_PC /* on PC, the array it is: the code reads its entries 1 to 19 */
extern u8 D_8004804C[];
#else
extern u8 D_8004804C;
#endif
#ifndef TARGET_PC /* on PC, the code uses the arrays that these lie in, port_decls.h's D_80071DA0 and D_80091CC0 */
extern u8 D_80071DB8;
extern u8 D_80091CD8;
extern u8 D_80092048;
extern s32 D_80092DF0;
extern u8 D_80092E08;
#endif

#ifdef TARGET_PC
/* PC: the arrays' records are port.h's SceneNode, which is larger than on the N64. */
void func_80014E44(s16 arg0, u8 arg1) {
    SceneNode *a = D_80091CC0[arg0];
    SceneNode *b = D_80071DA0[arg0];
    u32 i;

    for (i = 1; i < 28; i++) {
        a[i].unk18 = arg1;
    }
    if (a[20].parent == NULL) {
        a[20].unk18 = 0x80;
    }
    a[4].unk18 = 0x80;
    for (i = 1; i < 20; i++) {
        b[i].unk18 = D_8004804C[i] != 0 ? a[i].unk18 : 0x80;
    }
}
#else
void func_80014E44(s16 arg0, u8 arg1) {
    s32 a0;
    s32 v1;
    s32 v1b;
    u32 a2;
    u8 c;

    a2 = 1;
    v1 = arg0 * 0x1810 + 0xDC;
    do {
        *(&D_80091CD8 + v1) = arg1;
        a2 += 1;
        v1 += 0xDC;
    } while (a2 < 28);
    a0 = arg0 * 0x1810;
    if (*(s32 *)((u8 *)&D_80092DF0 + a0) == 0) {
        *(&D_80092E08 + a0) = 0x80;
    }
    *(&D_80092048 + a0) = 0x80;
    a2 = 1;
    c = 0x80;
    v1b = arg0 * 0x1130 + 0xDC;
    a0 += 0xDC;
    do {
        if (*(&D_8004804C + a2) != 0) {
            *(&D_80071DB8 + v1b) = *(&D_80091CD8 + a0);
            v1b += 0xDC;
        } else {
            *(&D_80071DB8 + v1b) = c;
            v1b += 0xDC;
        }
        a2 += 1;
        a0 += 0xDC;
    } while (a2 < 20);
}
#endif
