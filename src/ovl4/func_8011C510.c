#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[6];
    u16 unk82;
    u16 unk84;
    char pad86[4];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[2];
    s16 unkAA;
    s16 unkAC;
    char padAE[0x10];
    s16 unkBE;
    s16 unkC0;
    char padC2[0xA];
    s16 unkCC;
    char padCE[2];
    u16 unkD0;
    char padD2[0x1C];
    u8 unkEE;
    char padEF[0xD];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x15C];
    Vec3 unk288;
    char pad294[0x44];
    f32 unk2D8;
    char pad2DC[0x6C];
    SLOT_OF(struct { char pad0[0x18]; Vec3 unk18; char pad24[4]; u16 unk28; }) unk348;
    char pad34C[8];
    SLOT_OF(void) unk354;
} Man;                                  /* 0x358 */
extern Man D_80159990[];
s32 func_8012BF50(Man *, Vec3 *, s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif

s32 func_8011C510(Man *arg0, Man *arg1) {
    s32 n;

    n = func_8012BF50(arg0, NULL, arg1->unk9E);
    if (n != -1) {
        if (n >= 4 || func_8012E0DC(func_8012E294(arg0->unk10C, func_8012EA9C(&arg0->unk120, &D_80159990[n].unk120))) < 0x400) {
            return 1;
        }
    }
    return 0;
}
