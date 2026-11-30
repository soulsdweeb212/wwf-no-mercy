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

u8 func_80127048_ovl5(s32 arg0, s32 arg1, s32 arg2) {
    Move *p = D_80148390;

    while (p->unk0 != arg0 || p->unk1 != arg1 || p->unk2 != arg2) {
        p++;
        if (p->unk0 == 0xFF) {
            break;
        }
    }
    return p->unk64;
}
