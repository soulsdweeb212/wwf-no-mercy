#include "common.h"

typedef struct {
    char pad0[0x80];
    u16 unk80;
    u16 unk82;
    char pad84[0x10];
    u16 unk94;
    char pad96[0xA];
    s16 unkA0;
    char padA2[0x47];
    u8 unkE9;
    char padEA[0x358 - 0xEA];
} Man;
extern Man D_80159990[];

u16 func_80116130(void) {
    u16 flags = 0;
    s32 bit = 1;
    s32 bit2 = 0x40;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_80159990[i].unkA0 != -1) {
            if (D_80159990[i].unk94 & 1) {
                flags |= bit2;
            } else if (D_80159990[i].unkE9 & 0x10) {
                flags |= bit;
                if (D_80159990[i].unk80 & 0xC0) {
                    flags |= 0x10;
                }
                if (D_80159990[i].unk82 & 4) {
                    flags |= 0x20;
                }
            }
        }
        bit <<= 1;
        bit2 <<= 1;
    }
    return flags;
}
