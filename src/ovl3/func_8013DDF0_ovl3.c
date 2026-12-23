#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x74 - 0x62];
    s16 unk74;
} Part;
#endif

typedef struct {
    s32 cols;
    s32 rows;
} Size;

extern Size D_801581F0;

void func_8013DDF0_ovl3(Part *arg0) {
    if (arg0->unk60 & 0x80) {
        D_801581F0.cols = 0xF;
        D_801581F0.rows = 0x10D;
        return;
    }
    switch (arg0->unk60 & 0xFF) {
    case 0x40:
        D_801581F0.cols = 5;
        D_801581F0.rows = 0x14;
        break;
    case 0x44:
        D_801581F0.cols = 6;
        D_801581F0.rows = 2;
        break;
    case 0x45:
        D_801581F0.cols = 7;
        D_801581F0.rows = (arg0->unk74 + 6) / 7;
        break;
    case 0x48:
        D_801581F0.cols = 6;
        D_801581F0.rows = 6;
        break;
    case 0x49:
        D_801581F0.cols = 3;
        D_801581F0.rows = 5;
        break;
    default:
        D_801581F0.cols = 0xF;
        D_801581F0.rows = 6;
        break;
    }
}
