#include "common.h"

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

extern Cur D_801582A0;
#ifdef TARGET_PC
/* PC: D_8015B81C, D_8015B824 and D_8010555A are no variables of their own: 0x8015B818 to 0x8015B827 is one object of
 * four s32, whose second and fourth they are (this file reads D_8015B824 as an array), and D_8010555A is the second
 * of the text entry's two buffers of 0x22 bytes at D_80105538 (func_8013DEE4_ovl3). D_8015B818 is declared whole so
 * that its words lie inside the declared object (the sanitizers check that); its first word is [0]. */
extern s32 D_8015B818[4];
#define D_8015B81C D_8015B818[1]
#define D_8015B824 (&D_8015B818[3])
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
#else
extern s32 D_8015B818;
extern s32 D_8015B81C;
extern s32 D_8015B824[];
extern u8 D_8010555A[];
#endif

void func_8013E500_ovl3(u8 *);
void bzero(void *, s32);
void func_800DDB74_ovl1(u8 *, s32, s32);
void func_8013E924_ovl3(void);

void func_8013E9B4_ovl3(void) {
#ifdef TARGET_PC
    /* PC: the first word of D_8015B818 is [0], as above. */
    if (D_801582A0.pos != 0) {
        D_8015B81C = D_801582A0.col * 10;
    } else {
        D_8015B818[0] = D_801582A0.col + D_801582A0.row * 6;
    }
    D_8015B824[0] = (u8)(D_8015B818[0] * 8 + D_8015B81C / 10);
#else
    if (D_801582A0.pos != 0) {
        D_8015B81C = D_801582A0.col * 10;
    } else {
        D_8015B818 = D_801582A0.col + D_801582A0.row * 6;
    }
    D_8015B824[0] = (u8)(D_8015B818 * 8 + D_8015B81C / 10);
#endif
    func_8013E500_ovl3(D_8010555A);
    bzero(D_8010555A, 0x15);
    func_800DDB74_ovl1(D_8010555A, D_8015B824[0], 1);
    if (D_801582A0.pos != 0) {
        D_801582A0.col = 0xF;
        D_801582A0.row = 5;
        return;
    }
    D_801582A0.pos = 1;
    func_8013E924_ovl3();
}
