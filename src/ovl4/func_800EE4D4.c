#include "common.h"

extern s16 D_80159A30[];
extern u16 D_80159A1C[];
extern u16 D_80159A12[];
extern s16 D_801451BC[];

u16 func_800EE594(void);

u16 func_800EE5D8(void);

u16 func_800EE640(void);

s16 func_800EE4D4(u8 *p) {
    int v;
    u16 f = *(u16 *)(p + 0x26);
    u16 t;
    if (f & 8) {
        t = *(u16 *)(p + 0x24);
        if ((u32)(t - 0x19) < 3) v = 1;
        else if ((u32)(t - 0x2E) < 3 || (u32)(t - 0x33) < 3) v = 2;
        else v = 0;
    } else if (f & 0x10) {
        v = 1;
    } else {
        t = *(u16 *)(p + 0x24);
        if ((u32)(t - 0xC4) < 4) v = 1;
        else if ((u32)(t - 0x172) < 3) v = 1;
        else if ((u32)(t - 0x97) < 2) v = 1;
        else if ((u32)(t - 0x9C) < 4) v = 1;
        else v = -((*(u16 *)(p + 0x28) & 0x2000) == 0) & 3;
    }
    return D_801451BC[v];
}
