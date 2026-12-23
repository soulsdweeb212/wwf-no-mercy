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
    s16 unk50;
} Part;
#endif

void func_8012DCA0_ovl3(Part *arg0, Part *arg1, s32 arg2) {
    switch (arg2) {
    case 1:
        if (arg0->unk4C) {
            arg0->unk4C = 1;
            arg1->unk4C = 0;
        } else {
            arg1->unk4C = 1;
        }
        break;
    case 2:
        arg0->unk4C = 1;
        arg1->unk4C = 1;
        break;
    case 3:
        arg0->unk4C = 2;
        arg1->unk4C = 1;
        break;
    }
    arg0->unk50 = arg0->unk4C << 7;
    arg1->unk50 = arg1->unk4C << 7;
}
