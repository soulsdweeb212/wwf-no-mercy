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
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
    SLOT_OF(void) unk348;
#else
    struct { char pad0[0x18]; Vec3 unk18; char pad24[4]; u16 unk28; } *unk348;
#endif
    char pad34C[8];
    SLOT_OF(void) unk354;
} Man;                                  /* 0x358 */
u16 func_8011C1C8(Man *, Man *);

s32 func_8011C3E4(Man *arg0, Man *arg1, u16 arg2) {
    s32 flag = 0;

    switch (arg0->unkCC) {
    case 0:
    case 2:
        if ((arg2 & 0x200) && arg0->unk120.x < -125.0) {
            flag = 1;
        } else if ((arg2 & 0x100) && arg0->unk120.x > 125.0) {
            flag = 1;
        }
        break;
    case 1:
    case 3:
        if ((arg2 & 0x400) && arg0->unk120.z < -125.0) {
            flag = 1;
        } else if ((arg2 & 0x800) && arg0->unk120.z > 125.0) {
            flag = 1;
        }
        break;
    }
    if (flag != 0) {
    if ((arg2 & func_8011C1C8(arg0, arg1))) {
        return 2;
    }
    return 1;
    }
    return 0;
}
