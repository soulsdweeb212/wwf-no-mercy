#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015832C_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015832C D_8015832C_ovl3
#endif

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x3C];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;

typedef struct {
    u8 pad0[0x38];
    s8 unk38;
} S800AA050;

typedef struct {
    u8 unk0;
    u8 pad1[0x15];
    u8 unk16;
    u8 pad17[0x15];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

void func_8012EC60_ovl3(s32);
void func_8010B5D4_ovl3(s32, s32);
extern Menu D_801595A8;
extern S800AA050 D_800AA050;
extern Career D_80158170[];
extern s16 D_8015832C;

void func_80139B48_ovl3(void) {
    s32 n = 0;
    s32 k = D_800AA050.unk38;

    D_801595A8.unk14[D_801595A8.unk4].unk4A &= 0xFFF0;
    if (D_80158170[k].unk0 != 0) {
        n = 1;
        if (D_80158170[k].unk2C < 10) {
            n = 2;
            if (D_80158170[k].unk16 != 0) {
                n = 3;
                if (D_80158170[k].unk2D != 0) {
                    func_8012EC60_ovl3(0x506);
                    n = 9;
                }
            }
        }
    }
    if (D_8015832C > 0) {
        D_8015832C--;
    }
    func_8010B5D4_ovl3(0xF, n);
}
