#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Row;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x5A - 0x4C];
    u16 unk5A;
    u8 pad5C[0x60 - 0x5C];
    u16 unk60;
    u16 unk62;
} Part;
#endif

extern Row D_8014FB4C[];

u16 func_80133434_ovl3(Part *arg0, s32 arg1) {
    Row *row;

    arg0->unk60 = arg1;
    row = &D_8014FB4C[arg1 & 0xFF];
    arg0->unk4A = (row->unk2 - 1) << 8;
    arg0->unk5A = row->unk6;
    arg0->unk62 = 0;
    return row->unk4;
}
