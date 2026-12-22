#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0xC];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
    u8 pad18[0x120];
} Menu;

extern Menu D_80158360[];
extern u16 D_80106640;
extern s32 D_8015B9E0;

s32 func_80137B34_ovl3(s32 arg0) {
    Part *p = &D_80158360[arg0].unk14[9];
    s32 n = p->unk7A;

    if (D_80106640 & 0x800) {
        n--;
        if (n < 0) {
            n = p->unk74 + p->unk76 - 1;
        }
        D_8015B9E0 = 0x404;
    } else if (D_80106640 & 0x400) {
        n++;
        D_8015B9E0 = 0x404;
        if (n >= p->unk74 + p->unk76) {
            n = 0;
        }
    } else if (D_80106640 & 0x300) {
        if (n >= p->unk74) {
            n -= p->unk74;
        } else {
            n += p->unk74;
            if (n >= p->unk74 + p->unk76) {
                n = p->unk74 + p->unk76 - 1;
            }
        }
        D_8015B9E0 = 0x404;
    }
    if (n != p->unk7A) {
        p->unk7A = n;
        return arg0;
    }
    return -1;
}
