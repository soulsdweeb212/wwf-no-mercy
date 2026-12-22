#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * lie further on; this file writes its fields +0xE0, +0xE2, +0xE4 and +0xEE, which have the same names there.
 * ScenePicture's +0xE4 is a u16 where this view has an s16; a store keeps the same 16 bits either way. */
typedef ScenePicture Unk80118F74;
#else
typedef struct {
    u8 pad0[0xE0];
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    u8 padE6[8];
    s16 unkEE;
} Unk80118F74;
#endif

typedef struct {
    u8 unk0;
    s8 unk1;
    u16 unk2;
} Unk8016CDB8;

extern Unk8016CDB8 *D_8016CDB8;

void func_80118F74_ovl2(Unk80118F74 *arg0, s32 arg1) {
    arg0->unkEE = -arg1 * 10;
    switch (D_8016CDB8->unk0) {
    case 0x22:
        if (arg1 < 30) {
            arg0->unkE0 = arg1 * 8;
            arg0->unkE2 = arg1 * 4;
            arg0->unkE4 = 0x200 - (arg1 << 8) / 30;
        } else {
            arg0->unkE0 = 0xF0;
            arg0->unkE2 = 0x78;
            arg0->unkE4 = 0x100;
        }
        break;
    case 0x11:
        arg0->unkE0 = -0xF0;
        arg0->unkE2 = -0x78;
        arg0->unkE4 = 0x400;
        arg0->unkEE = -arg1 * 10;
        break;
    case 0x21:
        arg0->unkE0 = 0;
        arg0->unkE2 = 0;
        arg0->unkE4 = 0x200;
        arg0->unkEE = -arg1 * 10;
        break;
    case 0x24:
        if (arg1 >= 20) {
            arg0->unkE0 = 0xF0;
            arg0->unkE2 = 0x78;
            arg0->unkE4 = 0x180 - ((arg1 - 20) << 7) / 20;
        } else {
            arg0->unkE4 = 0;
        }
        break;
    default:
        arg0->unkE0 = 0;
        arg0->unkE2 = 0;
        arg0->unkE4 = 0x200;
        arg0->unkEE = -arg1 * 10;
        break;
    }
}
