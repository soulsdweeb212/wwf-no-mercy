#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 name[0x5C];
    u8 unk5F;
    u8 unk60[4];
    u8 unk64;
    u8 unk65[3];
} Move; /* 0x68 bytes */

extern Move D_80148390[];

void func_801271D4_ovl5(s16 *arg0, s32 arg1) {
    Move *p = &D_80148390[arg1];
    s32 i;
    s32 j;
    u8 flag = p->unk5F;

    arg0[0] = p->unk60[0];
    arg0[1] = p->unk60[1];
    arg0[2] = p->unk60[2];
    arg0[3] = p->unk60[3];
    arg0[4] = 0;
    for (i = 0; i < 5; i++) {
        if (arg0[i] == 0) {
            if (flag != 0) {
                flag = 0;
            } else {
                arg0[i] = -1;
            }
        }
    }
    for (i = 1; i < 5; i++) {
        if (arg0[i] == 0) {
            for (j = i; j > 0; j--) {
                arg0[j] = arg0[j - 1];
            }
            arg0[0] = 0;
            break;
        }
    }
}
