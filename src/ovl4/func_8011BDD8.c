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
    struct { char pad0[0x18]; Vec3 unk18; char pad24[4]; u16 unk28; } *unk348;
    char pad34C[8];
    void *unk354;
} Man;                                  /* 0x358 */
typedef struct Task {
    char pad0[0x2C];
    Man *unk2C;
    Man *unk30;
} Task;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_8011C510(Man *, Man *);
void func_8012F660(Task *, s32);

void func_8011BDD8(Task *arg0) {
    switch (arg0->unk2C->unk18) {
    case 0:
        func_8012F848(arg0->unk2C, arg0->unk30->unkA6 + 1, 3);
        arg0->unk2C->unk18++;
        break;
    case 1:
        if (arg0->unk2C->unkA2 <= 0) {
            arg0->unk2C->unk10C = func_8012E13C(arg0->unk2C->unk10C, (arg0->unk30->unk9C & 1) ? -0x400 : 0x400);
            func_8012F848(arg0->unk2C, arg0->unk30->unkA6 + 1, 1);
            arg0->unk2C->unk18++;
        }
        break;
    case 2:
        if (arg0->unk30->unk9C & 2) {
            func_8012F848(arg0->unk2C, arg0->unk30->unkA6 + 1, 3);
            arg0->unk2C->unk18++;
        } else if (arg0->unk30->unk9C & 4) {
            func_8012F848(arg0->unk2C, arg0->unk30->unkA6 + 1, 3);
            arg0->unk2C->unk18 += 2;
        } else if (func_8011C510(arg0->unk2C, arg0->unk30)) {
            arg0->unk30->unk9C |= 4;
        }
        break;
    case 3:
        if (arg0->unk2C->unk14 == 0x12) {
            arg0->unk2C->unk82 |= 0x1000;
            arg0->unk2C->unk8A |= 0x2000;
        }
        func_8012F660(arg0, arg0->unk2C->unk14 == 0x12 ? 0xA57 : 0xA58);
        break;
    case 4:
        func_8012F660(arg0, 0);
        break;
    }
}
