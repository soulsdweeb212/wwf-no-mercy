#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[2];
    s8 unk4F;
} Part;
#endif

extern s8 D_801507D0[];

void func_8012D2A0_ovl3(Part *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk48 = D_801507D0[arg1 * 2];
    arg0->unk4F = D_801507D0[arg1 * 2 + 1];
    arg0->unk4A = (arg0->unk4A | arg2) & ~arg3;
}
