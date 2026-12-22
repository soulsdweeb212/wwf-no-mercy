#include "common.h"

#ifdef TARGET_PC
/* PC: D_8010555A is no variable of its own: it is the second of the text entry's two buffers of 0x22 bytes at
 * D_80105538 (func_8013DEE4_ovl3). */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
#else
extern u8 D_8010555A[];
#endif
extern struct { s32 col; s32 row; s32 unk8; s32 pos; } D_801582A0;
void func_8013E500_ovl3(u8 *);

void func_8013EB98_ovl3(void) {
    u8 *p;

    if (D_8010555A[0] == 0) {
        D_801582A0.col = 15;
        D_801582A0.row = 5;
        return;
    }
    func_8013E500_ovl3(D_8010555A);
    if (D_8010555A[D_801582A0.pos] == 0) {
        D_801582A0.pos--;
        D_8010555A[D_801582A0.pos] = 0;
        return;
    }
    p = &D_8010555A[D_801582A0.pos];
    while (*p != 0) {
        p[0] = p[1];
        p++;
    }
}
