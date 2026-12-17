#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[0xD3];
} Spr;

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk80132CC0;

void func_8011B5E8_ovl2(void);
void func_8011B62C_ovl2(void);
s32 func_8011D05C_ovl2(Unk80132CC0 *, Spr *, s32, s32);
extern s32 D_800F5510;
extern Unk80132CC0 D_80132CC0[];
extern s32 D_8014E634;
extern Spr D_80150640[];
extern s16 D_801525B4;
extern s16 D_801525B8;
extern s16 D_801525BA;
extern s16 D_801525BC;

/* func_8011D2F8_ovl2 - name: setSceneModels(set, choice, extra)
 *
 * Fills the 32 scene models of D_80150640 from up to two lists of D_80132CC0 (func_8011D05C_ovl2), which set, choice
 * and extra pick, and hides the rest. A negative set turns the models off (D_8014E634 = -1).
 */
void func_8011D2F8_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    s32 a[2];
    s32 b[2];
    s32 c[2];
    Spr *p;
    s32 i;

    if (arg0 < 0) {
        D_8014E634 = -1;
        return;
    }
    a[0] = a[1] = -1;
    b[0] = b[1] = 0;
    c[0] = c[1] = 0;
    if (arg0 < 10) {
        if (arg2 >= 5) {
            a[1] = arg2 - 5;
        } else if (arg2 >= 0) {
            a[1] = arg0 + 0x14;
            b[1] = arg2;
        }
    } else if (arg0 < 0x14) {
        if (arg1 >= 0) {
            a[0] = arg0;
            if (arg1 == 2 || arg1 == 9) {
                b[0] = 1;
            }
        }
        if (arg2 >= 5) {
            a[1] = arg2 - 5;
        } else if (arg2 >= 0) {
            a[1] = arg0 + 10;
            b[1] = arg2;
            c[1] = -0xA28;
        }
    }
    func_8011B5E8_ovl2();
    if (a[0] < 0 && a[1] < 0) {
        D_801525BC = -1;
        D_8014E634 = -1;
        return;
    }
    p = D_80150640;
    D_8014E634 = 0;
    D_801525BA = 0;
    D_801525B8 = 1;
    D_801525BC = arg1;
    D_801525B4 = 0;
    for (i = 0; i < 2; i++) {
        if (a[i] >= 0) {
            p += func_8011D05C_ovl2(&D_80132CC0[a[i]], p, b[i], c[i]);
        }
    }
    for (i = D_801525B4; i < 32; i++, p++) {
        p->unk20 |= 0x80;
        p->unk10 = 0;
    }
    if (D_800F5510 != 0) {
        func_8011B62C_ovl2();
    }
}
