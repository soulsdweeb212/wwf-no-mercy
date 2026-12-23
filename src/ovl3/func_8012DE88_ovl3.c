#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC), their definitions MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[3];
    s16 unk50;
    u8 pad52[0xE];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[0x1C];
} Part;
#endif

void func_8012DE88_ovl3(Part *arg0, s8 *arg1, s32 arg2) {
    s32 i;

    for (i = 0; arg1[i] >= 0; i++, arg0++) {
        if (arg1[i] == 0x35) {
            arg0->unk4A |= 1;
            arg0->unk60 = 0xFFFF;
            arg0[-1].unk40 = (arg0[-1].unk64->unk0 + arg0->unk64->unk0) / 2;
        } else {
            arg0->unk4A &= 0xFFF0;
            arg0->unk60 = arg1[i] + 0x700;
            arg0->unk40 = arg0->unk64->unk0;
            arg0->unk44 = arg0->unk64->unk2;
        }
    }
    for (; i < arg2; i++, arg0++) {
        arg0->unk4A |= 1;
        arg0->unk60 = 0xFFFF;
    }
}
