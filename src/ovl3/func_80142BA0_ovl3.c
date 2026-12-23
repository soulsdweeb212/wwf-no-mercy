#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x27];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;
#endif

#ifdef TARGET_PC
/* PC: D_80106640 is no variable of its own: fields of overlay 1's PadRecord D_80106638 (D_80106640 +0x08). */
#define D_80106640 (D_80106638.unk8)
#else
extern u16 D_80106640;
#endif

s32 func_80142BA0_ovl3(Part *arg0, s32 arg1) {
    s32 old = arg0->unk4C + arg0->unk74;
    s32 last;
    s32 top;
    s32 row;
    s32 n;

    if (arg1 < arg0->unk76) {
        last = arg1 - 1;
    } else {
        last = arg0->unk76 - 1;
    }
    top = arg0->unk74;
    row = arg0->unk4C;
    if (D_80106640 & 0x800) {
        row--;
    } else if (D_80106640 & 0x400) {
        row++;
        if (row >= arg0->unk76 - 1) {
            row = arg0->unk76 - 1;
        }
    } else if (D_80106640 & 8) {
        row -= arg1;
    } else if (D_80106640 & 4) {
        row += arg1;
    }
    if (row < 0) {
        top += row;
        row = 0;
    } else if (last < row) {
        top += row - last;
        row = last;
    }
    if (top < 0) {
        top = 0;
    } else {
        n = arg0->unk76 - arg1;
        if (top >= n) {
            top = n;
            if (top < 0) {
                top = 0;
            }
        }
    }
    if (arg0->unk74 != top) {
        arg0->unk74 = top;
    }
    if (arg0->unk4C != row) {
        arg0->unk4C = row;
    }
    return -(old != arg0->unk4C + arg0->unk74);
}
