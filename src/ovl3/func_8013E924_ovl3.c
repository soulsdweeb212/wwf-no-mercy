#include "common.h"

extern s32 D_801582A0;
#ifdef TARGET_PC
/* PC: D_801582A4 and D_801582AC are no variables of their own: they are the row (+0x4) and the position (+0xC) of the
 * menus' cursor D_801582A0 (four s32). */
#define D_801582A4 (&D_801582A0)[1]
#define D_801582AC (&D_801582A0)[3]
#else
extern s32 D_801582A4;
extern s32 D_801582AC;
#endif
extern s32 D_8015B818;
#ifdef TARGET_PC
/* PC: D_8015B81C is no variable of its own: it is the second of the four s32 at D_8015B818. */
#define D_8015B81C (&D_8015B818)[1]
#else
extern s32 D_8015B81C;
#endif

void func_8013E924_ovl3(void) {
    if (D_801582AC != 0) {
        D_801582A4 = 5;
        D_801582A0 = D_8015B81C / 10;
        return;
    }
    D_801582A0 = D_8015B818 % 6;
    D_801582A4 = D_8015B818 / 6;
}
