#include "common.h"

typedef struct {
    int id; int state; char p8[6]; u16 e; char p10[8]; int f18; char p1c[8]; int f24;
} S;
extern S *D_8015A6F0;
extern char *D_80159618;
extern short D_80145EF8[];
extern short D_80145F00[];
extern s8 D_8016B590;
extern int func_8012DFF4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 and func_8012E040 */
extern int func_8012E040();
extern void func_800FCEB4();
#endif

void func_8010735C(void) {
    int a, b;
    switch (D_8015A6F0->state) {
    case 0:
        b = 0xF;
        if (*(u8 *)(D_80159618 + 0xEE) & 4) {
            a = 7;
        } else {
            b = D_80145EF8[D_8016B590];
            a = D_80145F00[D_8016B590];
            if (func_8012E040(0x64)) {
                b = 0xF;
                a = 5;
            }
        }
        {
            int r = func_8012DFF4() % (a * 2);
            D_8015A6F0->state++;
            D_8015A6F0->f18 = b + r - a;
        }
        break;
    case 1:
        if (--D_8015A6F0->f18 < 0) {
            if (func_8012E040(0x1F4)) D_8015A6F0->e = 0x8000;
            else D_8015A6F0->e = 0x4000;
            D_8015A6F0->state++;
        }
        break;
    case 2:
        if (D_8015A6F0->f24 != 0x22) func_800FCEB4(0);
        break;
    }
}
