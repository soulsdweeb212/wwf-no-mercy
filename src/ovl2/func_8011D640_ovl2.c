#include "common.h"

void func_8011B190_ovl2(void);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8011B224_ovl2, which takes the parent node, and overlay 1's node D_801055C0 (port.h's
 * SceneNode); func_8011D4F8_ovl2 takes no parameters. */
void func_8011D4F8_ovl2(void);
#else
void func_8011B224_ovl2(u8 *, s32);
void func_8011D4F8_ovl2(u8 *, s32);
extern u8 D_801055C0[];
#endif
extern s32 D_801056CC;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801056D4[4]; the other three are its entries 1 to 3 */
extern s16 D_801056D4;
extern s16 D_801056D6;
extern s16 D_801056D8;
extern s16 D_801056DA;
#else
#define D_801056D6 D_801056D4[1]
#define D_801056D8 D_801056D4[2]
#define D_801056DA D_801056D4[3]
#endif
#ifdef TARGET_PC
/* PC: overlay 5 writes four s32s from D_801056E0 (its scene's unk4C0, func_80107200_ovl5), so D_801056E0 is one
 * object of 0x10 bytes and D_801056EC is its fourth (pc_rules 3.8). */
extern s32 D_801056E0[4];
#define D_801056EC (D_801056E0[3])
#else
extern s32 D_801056EC;
#endif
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
#ifndef TARGET_PC /* on PC, x is not passed: the N64 passes this unset local to callees that do not read it */
    s32 x;
#endif
    s32 i;

#ifdef TARGET_PC
    /* PC: func_8011D4F8_ovl2 reads no parameters (the N64 passes two). */
    func_8011D4F8_ovl2();
#else
    func_8011D4F8_ovl2(D_801055C0, x);
#endif
    D_801056CC = -1;
    D_8010612C = 0xFF;
#ifdef TARGET_PC
    /* PC: D_801056D4 is the array's first entry (port_decls.h). */
    D_801056D4[0] = D_801056D6 = D_801056D8 = D_801056DA = 0x80;
#else
    D_801056D4 = D_801056D6 = D_801056D8 = D_801056DA = 0x80;
#endif
    D_80106470 = 0;
    D_80106518 = -1;
    D_8014E634 = -1;
    D_801056EC = 0;
    D_8014E630 = D_80132DB0;
    for (i = 0; i < 16; i++) {
        D_80152708[i] = 0;
        D_80152728[i] = i;
    }
#ifdef TARGET_PC
    /* PC: func_8011B224_ovl2 takes the parent node's address, which the N64 passes in a0; it reads nothing more. */
    func_8011B224_ovl2(&D_801055C0);
#else
    func_8011B224_ovl2(D_801055C0, x);
#endif
    func_8011B190_ovl2();
    D_80132DC0 = 0;
}
