#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

u8 *func_800DD7E8_ovl1(u8 *, s32);
extern S800AA050 D_800AA050;
extern u16 D_80148BB8[];

u8 *func_80113238_ovl3(u8 *p, s32 arg1) {
    switch (arg1 & 0xF00) {
    case 0x100:
    case 0x200:
    case 0x300:
        if ((arg1 & 0xFF) != 0xFF) {
            if ((arg1 & 0xF00) == 0x300) {
                p = func_800DD7E8_ovl1(p, 0xF123);
            }
        } else {
            p = func_800DD7E8_ovl1(p, 0xF0D7);
        }
        if ((arg1 & 0xF00) == 0x200) {
            p = func_800DD7E8_ovl1(p, 0xF124);
        }
        *p = 0;
        break;
    case 0x400:
        p = func_800DD7E8_ovl1(p, D_80148BB8[D_800AA050.unk34]);
        *p = 0;
        break;
    default:
        *p = 0;
        break;
    }
    return p;
}
