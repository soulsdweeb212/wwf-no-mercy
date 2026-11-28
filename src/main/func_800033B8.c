#include "common.h"

s32 func_80027494(s16);
s32 func_80027514(s16, s16, s16, s16, s16);
void func_800037BC(s32);
void func_80027D38(s32);
extern s16 D_80043626;
extern s32 D_80043620;
extern s32 D_80062BFC;
extern s32 D_8038F800;
extern s32 D_803C7C00;

s32 func_80003644(s16 a) {
    if (D_80043626 == 0) {
        return func_80027494(a);
    }
    return 0;
}

s32 func_8000367C(s16 a, s16 b, s16 c, s16 d, s16 e) {
    if (D_80043626 == 0) {
        return func_80027514(a, b, c, d, e);
    }
    return 0;
}

s32 func_800037EC(s16 a) {
    if (D_80043626 == 0) {
        func_800037BC(0);
        func_80027D38(D_80062BFC);
        D_80043620 = func_80027494(a);
        return D_80043620;
    }
    return 0;
}

void func_800033B8(void) {
    s32 *p = &D_803C7C00;
    u32 i = 0;
    s32 *q;
    do {
        *p++ = 0;
        i++;
    } while (i <= 0xE0FF);
    q = &D_8038F800;
    i = 0;
    do {
        *q++ = 0;
        i++;
    } while (i <= 0xE0FF);
}
