#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's SceneNode, whose addresses take 8 bytes each */
typedef SceneNode Digit;
#else
typedef struct Digit {
    u8 pad0[0x14];
    s32 *unk14;
    u8 pad18[0xDC - 0x18];
} Digit;
#endif
extern u16 D_80144B54[];
extern s8 D_801532C8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Digit D_801532E0[];
#endif
#ifdef TARGET_PC /* on PC, port.h's SpritePair, 16 bytes */
extern SpritePair D_80153730[];
#else
extern u8 D_80153730[];
#endif
extern s16 D_80154632;
void func_8000FA54(Digit *, void *, f32, f32);
void func_800DDA6C(void);

void func_800DFED0(s16 sec, s16 min) {
    s8 digits[5];
    u32 i;
    s8 d;

    if (min > 60) {
        min = 60;
        sec = 0;
    }
#ifdef TARGET_PC
    if (D_801532E0[0].work->key & 0x80) {
#else
    if (*D_801532E0[0].unk14 & 0x80) {
#endif
        for (i = 0; i < 5; i++) {
            D_801532C8[i] = -1;
#ifdef TARGET_PC
            D_801532E0[i].work->key &= ~0x80;
#else
            *D_801532E0[i].unk14 &= ~0x80;
#endif
        }
    }
    if (min == 0 && sec == 0 && D_80154632 == 0) {
        func_800DDA6C();
    }
    digits[0] = (s16)(min % 100) / 10;
    digits[1] = min % 10;
    digits[2] = 10;
    digits[3] = (s16)(sec % 100) / 10;
    digits[4] = sec % 10;
    for (i = 0; i < 5; i++) {
        d = digits[i];
        if (D_801532C8[i] != d) {
            D_801532C8[i] = d;
#ifdef TARGET_PC
            func_8000FA54(&D_801532E0[i], &D_80153730[d], D_80144B54[i], 208.0f);
#else
            func_8000FA54(&D_801532E0[i], D_80153730 + d * 8, D_80144B54[i], 208.0f);
#endif
        }
    }
}
