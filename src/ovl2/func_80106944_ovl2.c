#include "common.h"

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u16 unk108;
} S800A9478;

void func_800E2CAC_ovl1(void);
void func_800EA774_ovl1(s32);
void func_8010B778_ovl2(s32);
void func_8010E648_ovl2(s32);
extern s32 D_80000300;
extern s32 D_8000030C;
extern u8 D_800457AB;
extern s32 D_8009ED18;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s32 D_800A9418;
extern S800A9478 D_800A9478;
extern s32 D_800F2954;
extern s32 D_80104CFC;
extern s32 D_801056E0;
#ifdef TARGET_PC
/* PC: D_8010663C is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663C D_80106638.held
#else
extern u16 D_8010663C;
#endif

void func_80106944_ovl2(void) {
    D_80104CFC = 0;
    D_801056E0 = -1;
    D_800A9478.unk108++;
    if (D_800457AB == 0) {
        if (D_80000300 == 0) {
            D_800A872C = 0x61;
            D_8009ED18 = 0;
            D_800A10D4 = 1;
        } else if (D_800F2954 == 0) {
            D_800A872C = 0x61;
            D_8009ED18 = 0;
        } else if (D_8010663C & 0x1000) {
            D_800A872C = 0x50;
            D_8009ED18 = 0;
            D_800A9418 = 0;
        } else if (D_8000030C == 0) {
            func_800E2CAC_ovl1();
        }
    }
    D_800457AB = 1;
    if (D_800A872C >= 0x2F) {
        D_8009ED18++;
        func_800EA774_ovl1(D_800A872C);
    } else if (D_800A872C >= 0x29) {
        D_8009ED18++;
        func_8010E648_ovl2(D_800A872C);
    } else if (D_800A872C != 0) {
        D_8009ED18++;
        func_8010B778_ovl2(D_800A872C);
    }
}
