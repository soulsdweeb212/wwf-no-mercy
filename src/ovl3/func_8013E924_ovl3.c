#include "common.h"

#ifdef TARGET_PC
/* PC: D_801582A4 and D_801582AC are no variables of their own: they are the row (+0x4) and the position (+0xC) of the
 * menus' cursor D_801582A0 (four s32); D_8015B81C is the second of the four s32 at D_8015B818. D_801582A0 and
 * D_8015B818 are declared whole so that those words lie inside the declared objects (the sanitizers check that); the
 * first word of each is [0]. */
extern s32 D_801582A0[4];
#define D_801582A4 D_801582A0[1]
#define D_801582AC D_801582A0[3]
extern s32 D_8015B818[4];
#define D_8015B81C D_8015B818[1]

void func_8013E924_ovl3(void) {
    if (D_801582AC != 0) {
        D_801582A4 = 5;
        D_801582A0[0] = D_8015B81C / 10;
        return;
    }
    D_801582A0[0] = D_8015B818[0] % 6;
    D_801582A4 = D_8015B818[0] / 6;
}
#else
extern s32 D_801582A0;
extern s32 D_801582A4;
extern s32 D_801582AC;
extern s32 D_8015B818;
extern s32 D_8015B81C;

void func_8013E924_ovl3(void) {
    if (D_801582AC != 0) {
        D_801582A4 = 5;
        D_801582A0 = D_8015B81C / 10;
        return;
    }
    D_801582A0 = D_8015B818 % 6;
    D_801582A4 = D_8015B818 / 6;
}
#endif
