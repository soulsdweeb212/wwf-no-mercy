#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Info;

typedef struct {
    Info *unk0;
    u8 pad4[0x14];
    u8 *unk18;
    u8 pad1C[0xD0];
    s16 unkEC;
    s8 unkEE;
    u8 padEF[5];
} Unk80150640;

void func_800173C0(s16);
void func_8011CF50_ovl2(u8 **, Unk80150640 *, s32);
extern u8 D_800F3DA0[];
extern s32 D_801056CC;
extern u8 *D_8014E638;
extern Unk80150640 D_80150640[];
extern s16 D_801525B4;
extern s16 D_801525B6;

/* func_8011DAFC_ovl2 - name: buildSceneModelLists(arg0)
 *
 * Builds the display lists of the scene models in use into the buffer at D_8014E638 (func_8011CF50_ovl2), or gives
 * a model the empty list when it is off; then plays the sound one of them asked for (D_801525B6).
 */
void func_8011DAFC_ovl2(s32 arg0) {
    Unk80150640 *p;
    s32 i;

    D_801525B6 = -1;
    for (i = 0, p = D_80150640; i < D_801525B4; i++, p++) {
        if (p->unk0->unk0 == 0 || (D_801056CC < 0 && (p->unk0->unk2 & 0x20))) {
            p->unkEC = -1;
            p->unk18 = D_800F3DA0;
            p->unkEE = 1;
        } else {
            p->unk18 = D_8014E638;
            p->unkEE = 0;
            func_8011CF50_ovl2(&D_8014E638, p, arg0);
            if (p->unkEC >= 0) {
                p->unkEC++;
            }
        }
    }
    if (D_801525B6 >= 0) {
        func_800173C0(D_801525B6);
    }
}
