#include "common.h"

#ifdef TARGET_PC
/* PC: an entry's +0x64 is its definition, MenuEntryDef; the entries are port_decls.h's MenuEntry (0xA0 bytes on the
 * PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[4];
    u16 unk4;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    u8 pad48[2];
    u16 unk4A;
    u8 pad4C[0xA];
    u8 unk56;
    u8 pad57[5];
    u16 unk5C;
    u8 pad5E[2];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0xC];
    s16 unk74;
    s16 unk76;
    u16 unk78;
    u8 pad7A[0xE];
} Part;
#endif

void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8010791C_ovl3(Part *, s32);

void func_80145030_ovl3(Part *arg0, Part *arg1) {
    arg0->unk60 = arg1->unk60;
    arg0->unk56 = 0xFF;
    arg0->unk4A &= 0xFFF0;
    func_8012D2A0_ovl3(arg0, 4, 0x50, 0xA0);
    arg0->unk40 = arg1->unk40;
    arg0->unk44 = arg1->unk44;
    arg0->unk5C = arg1->unk64->unk4;
    arg0->unk74 = arg0->unk40;
    arg0->unk76 = arg0->unk44;
    arg0->unk78 = arg0->unk5C;
    arg0->unk4A &= 0xFFF0;
    func_8010791C_ovl3(arg0, -8);
}
