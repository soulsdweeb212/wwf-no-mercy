#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015832C_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. This file only stores 0 into unk44 (the N64's
 * sw of 0, the bits of the float 0.0). */
typedef MenuEntry Part;
#else

typedef struct {
    u8 pad0[0x44];
    s32 unk44;
    u8 pad48[4];
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x11];
    u16 unk60;
    u8 pad62[0x12];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0xC];
} Part;
#endif

void func_80133478_ovl3(s32);
s32 func_801412DC_ovl3(Part *);
s32 func_8013DEE4_ovl3(s32);
#ifdef TARGET_PC
/* PC: D_8015AA74 and D_8015AA64 are no variables of their own: the entries (+0x14) and +0x4 of screen 32 of
 * D_80158360. */
#define D_8015AA74 (D_80158360[32].unk14)
#define D_8015AA64 (D_80158360[32].unk4)
#else
extern Part *D_8015AA74;
extern s16 D_8015AA64;
#endif
extern u16 D_80104D08[4];
extern s16 D_8015832C;
extern s16 D_800457A4;

s32 func_8014194C_ovl3(s32 arg0) {
    Part *p = &D_8015AA74[D_8015AA64];
    s32 ret = 0x1E;

    if (arg0 == 0x20) {
        func_80133478_ovl3(0x20);
        D_80104D08[0] = p->unk74;
        switch (p->unk60) {
            case 0x5104:
            case 0x5105:
                p->unk44 = 0;
                break;
            case 0x510A:
                D_80104D08[0] = p->unk78 & 0xFF;
                D_80104D08[1] = p->unk78 >> 8;
                D_80104D08[2] = p->unk7A & 0xFF;
                D_80104D08[3] = p->unk7A >> 8;
                p->unk74 = D_80104D08[0];
                p->unk76 = 0;
                break;
            default:
                p->unk4C = p->unk4E = p->unk4D = func_801412DC_ovl3(p);
                break;
        }
        ret = 0x20;
    } else if (func_8013DEE4_ovl3(arg0) == 0) {
        ret = D_800457A4;
        if (D_8015832C > 0) {
            D_8015832C--;
        }
    }
    return ret;
}
