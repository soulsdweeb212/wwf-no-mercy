#include "common.h"

typedef struct Digit {
    u8 pad0[0x14];
    s32 *unk14;
    u8 pad18[0xDC - 0x18];
} Digit;
extern u16 D_80144B54[];
extern s8 D_801532C8[];
extern Digit D_801532E0[];
extern u8 D_80153730[];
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
    if (*D_801532E0[0].unk14 & 0x80) {
        for (i = 0; i < 5; i++) {
            D_801532C8[i] = -1;
            *D_801532E0[i].unk14 &= ~0x80;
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
#ifdef TARGET_PC /* on PC, an entry is port.h's SpritePair, 16 bytes */
            func_8000FA54(&D_801532E0[i], (SpritePair *)D_80153730 + d, D_80144B54[i], 208.0f);
#else
            func_8000FA54(&D_801532E0[i], D_80153730 + d * 8, D_80144B54[i], 208.0f);
#endif
        }
    }
}
