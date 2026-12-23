#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8); a
 * screen is MenuScreen (its entries at +0x14 are a pointer, 8 bytes). */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x3C];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
} Menu;
#endif

s32 func_8013765C_ovl3(s32 arg0, Menu *arg1) {
    s32 i;

    if (!(arg1->unk14[arg0].unk4A & 0xF)) {
        return arg0;
    }
    i = arg0;
    while (TRUE) {
        i--;
        arg0++;
        if (i >= 0) {
            if (!(arg1->unk14[i].unk4A & 0xF)) {
                return i;
            }
        }
        if (arg0 < 9) {
            if (!(arg1->unk14[arg0].unk4A & 0xF)) {
                return arg0;
            }
        }
        if ((i < 0) & (arg0 >= 9)) {
            return -1;
        }
    }
}
