#include "common.h"

typedef struct {
#ifdef TARGET_PC
    /* PC: the record is port_decls.h's SceneModel, whose node is longer on the PC: the fields below lie further on. */
    u8 pad0[SCENE_MODEL_PC_OFFSET(0xEC)];
#else
    u8 pad0[0xEC];
#endif
    s16 unkEC;
    u8 unkEE;
    u8 unkEF;
    u8 unkF0;
    u8 unkF1;
    u8 unkF2;
} Spark;
#ifdef TARGET_PC /* PC: the view's fields lie where SceneModel has them */
_Static_assert(offsetof(Spark, unkEC) == offsetof(SceneModel, unkEC) &&
                   offsetof(Spark, unkEF) == offsetof(SceneModel, unkEF) &&
                   offsetof(Spark, unkF2) == offsetof(SceneModel, unkF2),
               "Spark is this file's view of SceneModel");
#endif

s32 func_80036110(void);
extern u8 D_80131408[];
extern s16 D_801525BC;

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
