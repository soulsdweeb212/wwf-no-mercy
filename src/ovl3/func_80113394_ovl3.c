#include "common.h"

typedef struct {
    u8 pad0[0x80];
    s8 unk80;
} S8009FDEC;

u8 *func_800DD7E8_ovl1(u8 *, s32);
extern S8009FDEC D_8009FDEC;
extern u16 D_80148D9C[];

u8 *func_80113394_ovl3(u8 *p) {
    u8 *end;

    *p++ = '<';
    p = func_800DD7E8_ovl1(p, D_80148D9C[D_8009FDEC.unk80]);
    p = func_800DD7E8_ovl1(p, 0xF653);
    /* needed for the order of the last instructions */
    do {
        *p = '>';
    } while (0);
    p++;
    end = p;
    *end = 0;
    return end;
}
