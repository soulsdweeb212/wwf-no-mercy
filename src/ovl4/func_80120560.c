#include "common.h"

typedef struct Joint {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    char pad18[0x64];
} Joint;                        /* 0x7C */
typedef struct Man {
    char pad0[0x9E];
    s16 unk9E;
} Man;
#ifdef TARGET_PC
/* PC: D_800A1160 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1160 ((Joint (*)[23])(D_800A1130 + 0x30))
#else
extern Joint D_800A1160[][23];
#endif
extern f32 D_801467A0[];
extern f32 D_8016B728[][28];

void func_80120560(Man *arg0) {
    s32 n = arg0->unk9E;
    s32 i;
    f32 dx;
    f32 dz;
    f32 d;

    for (i = 1; i < 20; i++) {
        dx = func_8012E0F0(D_800A1160[n][i].unk0 - D_800A1160[n][i].unkC);
        dz = func_8012E0F0(D_800A1160[n][i].unk8 - D_800A1160[n][i].unk14);
        if (dz < dx) {
            d = dx;
        } else {
            d = dz;
        }
        D_8016B728[n][i] = d * (D_801467A0[i] * 0.5);
    }
    D_8016B728[n][20] = 180.0f;
}
