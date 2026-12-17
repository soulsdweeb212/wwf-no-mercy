#include "common.h"

void func_8011B190_ovl2(void);
void func_8011B224_ovl2(u8 *, s32);
void func_8011D4F8_ovl2(u8 *, s32);
extern u8 D_801055C0[];
extern s32 D_801056CC;
extern s16 D_801056D4;
extern s16 D_801056D6;
extern s16 D_801056D8;
extern s16 D_801056DA;
extern s32 D_801056EC;
extern s32 D_8010612C;
extern s32 D_80106470;
extern s32 D_80106518;
extern u8 D_80132DB0[];
extern s32 D_80132DC0;
extern u8 *D_8014E630;
extern s32 D_8014E634;
extern s16 D_80152708[16];
extern s16 D_80152728[16];

/* func_8011D640_ovl2 - name: initSceneGraphics()
 *
 * Sets up the opening's models and quads (func_8011D4F8_ovl2, func_8011B224_ovl2 under D_801055C0), the small
 * picture cache (func_8011B190_ovl2), the light colour and the models' buffers.
 *
 * Worth knowing:
 *   - The N64 passes an unset local as a second argument to both set-up functions, which do not read it.
 */
void func_8011D640_ovl2(void) {
    f32 m[4][4];
    s32 x;
    s32 i;

    func_8011D4F8_ovl2(D_801055C0, x);
    D_801056CC = -1;
    D_8010612C = 0xFF;
    D_801056D4 = D_801056D6 = D_801056D8 = D_801056DA = 0x80;
    D_80106470 = 0;
    D_80106518 = -1;
    D_8014E634 = -1;
    D_801056EC = 0;
    D_8014E630 = D_80132DB0;
    for (i = 0; i < 16; i++) {
        D_80152708[i] = 0;
        D_80152728[i] = i;
    }
    func_8011B224_ovl2(D_801055C0, x);
    func_8011B190_ovl2();
    D_80132DC0 = 0;
}
