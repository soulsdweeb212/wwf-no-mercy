#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000093C. The thirteen variables hold the addresses of heap blocks (overlay 1's
 * func_800E7238_ovl1 allocates most of them), s32s on the N64; this file only frees them, so it declares them
 * void *. */
extern void *D_800F8804;
extern void *D_800F8808;
extern void *D_800F880C;
extern void *D_80104D28;
extern void *D_80105818;
extern void *D_80105B64;
extern void *D_8010642C;
extern void *D_8010644C;
extern void *D_80106494;
extern void *D_801064A8;
extern void *D_80106520;
extern void *D_8010665C;
extern void *D_80106678;
#else
s32 func_8000093C(s32);
extern s32 D_800F8804;
extern s32 D_800F8808;
extern s32 D_800F880C;
extern s32 D_80104D28;
extern s32 D_80105818;
extern s32 D_80105B64;
extern s32 D_8010642C;
extern s32 D_8010644C;
extern s32 D_80106494;
extern s32 D_801064A8;
extern s32 D_80106520;
extern s32 D_8010665C;
extern s32 D_80106678;
#endif

/* func_800E7404_ovl1 - name: freeMoveTables()
 *
 * Frees the 13 heap blocks of overlay 1's move tables (func_800E7238_ovl1 allocates them).
 */
void func_800E7404_ovl1(void) {
    func_8000093C(D_800F8808);
    func_8000093C(D_800F8804);
    func_8000093C(D_800F880C);
    func_8000093C(D_801064A8);
    func_8000093C(D_8010644C);
    func_8000093C(D_80105B64);
    func_8000093C(D_8010642C);
    func_8000093C(D_80106678);
    func_8000093C(D_80104D28);
    func_8000093C(D_80106520);
    func_8000093C(D_8010665C);
    func_8000093C(D_80105818);
    func_8000093C(D_80106494);
}
