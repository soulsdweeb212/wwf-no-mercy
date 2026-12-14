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
    char padA8[0x24];
    s16 unkCC;
    char padCE[2];
    u16 unkD0;
    char padD2[0x2A];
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
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern Man D_80159990[];

u16 func_8011C1C8(Man *arg0, Man *arg1) {
    s32 bits = 0;
    s32 i;
    s32 past;

    for (i = 0; i < 4; i++) {
        past = 0;
        if (i != arg0->unk9E && i != arg1->unk9E && D_80159990[i].unkA0 != -1 && (D_80159990[i].unk82 & 3)) {
            switch (arg0->unkCC) {
            case 0:
                if (D_80159990[i].unk120.z > 190.0) past = 1;
                break;
            case 1:
                if (D_80159990[i].unk120.x > 190.0) past = 1;
                break;
            case 2:
                if (D_80159990[i].unk120.z < -190.0) past = 1;
                break;
            case 3:
                if (D_80159990[i].unk120.x < -190.0) past = 1;
                break;
            }
            if (past) {
                switch (arg0->unkCC) {
                case 0:
                    if (D_80159990[i].unk120.x < arg0->unk120.x) {
                        bits |= 0x200;
                    } else {
                        bits |= 0x100;
                    }
                    break;
                case 1:
                    if (D_80159990[i].unk120.z > arg0->unk120.z) {
                        bits |= 0x800;
                    } else {
                        bits |= 0x400;
                    }
                    break;
                case 2:
                    if (D_80159990[i].unk120.x > arg0->unk120.x) {
                        bits |= 0x100;
                    } else {
                        bits |= 0x200;
                    }
                    break;
                case 3:
                    if (D_80159990[i].unk120.z < arg0->unk120.z) {
                        bits |= 0x400;
                    } else {
                        bits |= 0x800;
                    }
                    break;
                }
            }
        }
    }
    return bits;
}
