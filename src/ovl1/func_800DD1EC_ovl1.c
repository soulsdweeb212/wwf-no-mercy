#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[8];
} Unk8010581C;

typedef struct {
    s32 *unk0;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s32 unk10;
} Unk80106490;

void *func_800007D4(s32);
void func_800F286C_ovl1(void);
extern Unk8010581C *D_8010581C;
extern s32 D_80106154;
extern s32 D_80106260;
extern Unk80106490 *D_80106490;
extern s32 D_80106514;
extern s32 D_80106614;

/* func_800DD1EC_ovl1 - name: menuPagesInit()
 *
 * Allocates the 0x60 page slots and the 0x40 pages, frees them all, points each page's list at its own item (one
 * item), and clears four of overlay 1's counters; then calls func_800F286C_ovl1.
 */
void func_800DD1EC_ovl1(void) {
    s32 i;

    D_8010581C = func_800007D4(0x480);
    D_80106490 = func_800007D4(0x500);
    for (i = 0; i < 0x60; i++) {
        D_8010581C[i].unk0 = 0;
    }
    for (i = 0; i < 0x40; i++) {
        D_80106490[i].unk0 = &D_80106490[i].unk8;
        D_80106490[i].unk4 = 1;
        D_80106490[i].unk8 = 0;
        D_80106490[i].unk10 = 0;
    }
    D_80106260 = 0;
    D_80106154 = 0;
    D_80106514 = 0;
    D_80106614 = 0;
    func_800F286C_ovl1();
}
