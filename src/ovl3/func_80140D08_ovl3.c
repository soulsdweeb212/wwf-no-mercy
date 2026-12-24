#include "common.h"

s32 func_8000093C(s32);
extern s32 D_80105A18;
extern s32 D_80106148;
extern s32 D_80106618;
extern s32 D_80158334;
extern s32 D_8015B898;
extern s32 D_8015B924;

/* func_80140D08_ovl3 - name: closeWrestlerEditor()
 *
 * Frees the five heap blocks of the wrestler editor (func_80140A90_ovl3) and D_80105A18, and clears their pointers.
 */
void func_80140D08_ovl3(void) {
    func_8000093C(D_80106618);
    D_80106618 = 0;
    func_8000093C(D_80106148);
    D_80106148 = 0;
    func_8000093C(D_80158334);
    D_80158334 = 0;
    func_8000093C(D_8015B924);
    D_8015B924 = 0;
    func_8000093C(D_8015B898);
    D_8015B898 = 0;
    func_8000093C(D_80105A18);
    D_80105A18 = 0;
}
