#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port_decls.h's SceneModel, whose node (port.h's SceneNode) is longer on the PC, so its fields lie
 * further on; the fields this file reads and writes have the same names and types there. */
typedef SceneModel Spark;
#else
typedef struct {
    u8 pad0[0xEC];
    s16 unkEC;
    u8 unkEE;
    u8 unkEF;
    u8 unkF0;
    u8 unkF1;
    u8 unkF2;
} Spark;
#endif

s32 func_80036110(void);
extern u8 D_80131408[];
extern s16 D_801525BC;

/* func_8011CDE4_ovl2 - name: pickModelColour(model)
 *
 * Sets a scene model's colour (+0xF0 to +0xF2: red, green, blue) from the table D_80131408 (three bytes a colour),
 * picking the colour by the scene's colour mode D_801525BC:
 *   1: colour 3; 2: a random colour of the first 8; 3: by the model's frame counter (+0xEC / 4, in turn colours 1, 6
 *   and 2); 4: colour 1; 5: colour 4; 6: colour 2; 7: colour 5; 8: blinks between colours 6 and 0 every 4 frames;
 *   9: between colours 6 and 7 every frame; any other: the model's own colour (+0xEF).
 *
 * Terms:
 *   scene model   one of the 32 records of D_80150640 (0xF4 bytes each, fillSceneModels, func_8011D05C_ovl2): two
 *                 addresses, a scene node, then its own fields (place, frame counter at +0xEC, colour at +0xEF to
 *                 +0xF2).
 *
 * Worth knowing:
 *   - func_80036110 gives a random number (inferred); func_8011D05C_ovl2 also sets +0xEF from it.
 *   - Only func_8011CF50_ovl2 calls it, for a model that is not drawn by func_8011C440_ovl2.
 *   - "Every 4 frames" and "every frame" take it that +0xEC counts up by one a frame (inferred).
 */
void func_8011CDE4_ovl2(Spark *arg0) {
    s32 n;
    s16 t = D_801525BC - 1;

    switch (t) {
    case 0:
        n = 3;
        break;
    case 1:
        n = func_80036110() % 8;
        break;
    case 2:
        t = arg0->unkEC / 4;
        t = t % 3;
        switch (t) {
        case 0:
            n = 1;
            break;
        case 1:
            n = 6;
            break;
        default:
            n = 2;
            break;
        }
        break;
    case 3:
        n = 1;
        break;
    case 4:
        n = 4;
        break;
    case 5:
        n = 2;
        break;
    case 6:
        n = 5;
        break;
    case 7:
        n = (arg0->unkEC & 4) ? 6 : 0;
        break;
    case 8:
        n = (arg0->unkEC & 1) ? 6 : 7;
        break;
    default:
        n = arg0->unkEF;
        break;
    }
    arg0->unkF0 = D_80131408[n * 3];
    arg0->unkF1 = D_80131408[n * 3 + 1];
    arg0->unkF2 = D_80131408[n * 3 + 2];
}
