#include "common.h"

typedef struct {
    u8 pad0[0x16];
    u16 unk16;
} S80097EC0;

void func_800EBB68_ovl1(s32);
void func_800EC76C_ovl1(void);
s32 func_800EF190_ovl1(void);
void func_800F2860_ovl1(s32);
extern S80097EC0 D_80097EC0;
extern s32 D_800A872C;
extern s32 D_80102B38;
#ifdef TARGET_PC
/* PC: D_80106640 is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_80106640 D_80106638.unk8
#else
extern u16 D_80106640;
#endif
extern u16 D_801066D8;

void func_800EF258_ovl1(void) {
    D_80102B38 = 8;
    switch (D_80097EC0.unk16) {
    case 0:
        D_80102B38 = 15;
        func_800F2860_ovl1(1);
        func_800EC76C_ovl1();
        break;
    case 1:
        func_800F2860_ovl1(2);
        if (D_80106640 & 0xC00) {
            D_801066D8 ^= 1;
        }
        break;
    case 2:
        func_800EC76C_ovl1();
    case 3:
        func_800F2860_ovl1(3);
        break;
    case 4:
    case 5:
        func_800F2860_ovl1(5);
        break;
    case 6:
        func_800F2860_ovl1(8);
        if (D_80106640 & 0xC00) {
            D_801066D8 ^= 1;
        }
        break;
    case 10:
        func_800F2860_ovl1(9);
        break;
    case 7:
        if (func_800EF190_ovl1() != 0) {
            func_800EBB68_ovl1(8);
        }
    case 8:
        func_800F2860_ovl1(6);
        break;
    case 11:
        func_800F2860_ovl1(11);
        if (func_800EF190_ovl1() != 0) {
            D_800A872C = 0x6D;
        }
        break;
    }
}
