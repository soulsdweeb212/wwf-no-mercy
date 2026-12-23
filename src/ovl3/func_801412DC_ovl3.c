#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 unk0[0x74];
    s16 unk74;
    s16 unk76;
} Part;
#endif

s32 func_801412DC_ovl3(Part *arg0) {
    s32 n = arg0->unk76 - 8;

    if (n < arg0->unk74) {
        return n;
    }
    if (arg0->unk74 < 8) {
        return 0;
    }
    return arg0->unk74 - 4;
}
