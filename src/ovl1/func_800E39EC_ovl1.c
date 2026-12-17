#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Packed;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(u8);
#endif
extern u32 D_800A957C;
extern Slot D_800A95A0[];

void func_800E39EC_ovl1(Packed *arg0) {
    s32 flag = (D_800A957C & 2) != 0;
    Slot *p;
    s32 i;

    for (p = D_800A95A0, i = 0; i < 16; i++, p += flag + 1, arg0++) {
        p[0].unk0 = func_8000AE38(arg0->unk0);
        p[0].unk2 = arg0->unk2 & 3;
        p[flag].unk0 = func_8000AE38(arg0->unk1);
        p[flag].unk2 = (arg0->unk2 >> 2) & 3;
        p[0].unk3 = (arg0->unk2 >> 4) & 3;
    }
}
