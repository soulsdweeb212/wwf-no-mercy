#include "common.h"

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

extern Cur D_801582A0;
extern s32 D_8015B818;
extern s32 D_8015B81C;
extern s32 D_8015B824[];
extern u8 D_8010555A[];

void func_8013E500_ovl3(u8 *);
void bzero(void *, s32);
void func_800DDB74_ovl1(u8 *, s32, s32);
void func_8013E924_ovl3(void);

void func_8013E9B4_ovl3(void) {
    if (D_801582A0.pos != 0) {
        D_8015B81C = D_801582A0.col * 10;
    } else {
        D_8015B818 = D_801582A0.col + D_801582A0.row * 6;
    }
    D_8015B824[0] = (u8)(D_8015B818 * 8 + D_8015B81C / 10);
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
