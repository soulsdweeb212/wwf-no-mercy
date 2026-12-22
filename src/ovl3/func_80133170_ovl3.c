#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    u16 unk50;
    u8 pad52[0x5A - 0x52];
    u16 unk5A;
    u8 pad5C[0x60 - 0x5C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x74 - 0x64];
    s16 unk74;
    u16 unk76;
    u8 pad78[0x88 - 0x78];
} Part;

extern Part *D_80159A9C;
extern s16 D_80159A8C;
extern u16 D_80106640;
extern s32 D_8015B9E0;

s32 func_80133170_ovl3(void) {
    Part *p = &D_80159A9C[3];
    s32 r = -1;

    if (D_80159A8C == 3) {
        if (D_80106640 & 0x800) {
            p->unk74--;
            r = 0x13;
        } else if (D_80106640 & 0x400) {
            p->unk74++;
            r = 0x13;
        } else if (D_80106640 & 0x300) {
            p->unk76 ^= 1;
            r = 0x13;
        }
        if (p->unk74 < 0 || p->unk74 >= 8) {
            p->unk74 = -1;
            D_80159A8C = 4;
        }
    } else if (D_80106640 & 0xC00) {
        if (D_80106640 & 0x400) {
            p->unk74 = 0;
        } else {
            p->unk74 = 7;
        }
        D_80159A8C = 3;
        r = 0x13;
    }
    if (r == 0x13) {
        D_8015B9E0 = 0x404;
    }
    return r;
}
