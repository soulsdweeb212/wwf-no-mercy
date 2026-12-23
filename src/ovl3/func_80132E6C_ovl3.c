#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    u8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    u16 unk50;
    u8 pad52[0x62 - 0x52];
    u16 unk62;
} Part;
#endif

s32 func_80107968_ovl3(Part *, s32);

void func_80132E6C_ovl3(Part *arg0) {
    arg0->unk4D = arg0->unk4C = arg0->unk4E;
    arg0->unk50 = func_80107968_ovl3(arg0, arg0->unk4C);
    arg0->unk62 = 0;
    arg0->unk4A &= 0xFFF0;
}
