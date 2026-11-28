#include "common.h"

extern char D_80078240[];
extern int D_8007C098[], D_8007C1D8[], D_8007C588[], D_8007CE80[];
extern unsigned int D_8007D7A0;
extern void func_8000D3F0();
extern void func_80002268();

void func_8001D21C(void) {
    char *p = D_80078240;
    if (D_8007D7A0 % 15 == 0) {
        func_8000D3F0(p, D_8007C098[(D_8007D7A0 / 15) & 1]);
    }
    p += 0xDC;
    if (D_8007D7A0 % 12 == 0) {
        func_8000D3F0(p, D_8007C1D8[(D_8007D7A0 / 12) & 1]);
    }
    p += 0xDC;
    if (D_8007D7A0 % 10 == 0) {
        func_8000D3F0(p, D_8007C588[(D_8007D7A0 / 10) & 1]);
    }
    p += 0xDC;
    if ((D_8007D7A0 & 7) == 0) {
        func_8000D3F0(p, *(int *)((char *)D_8007CE80 + ((D_8007D7A0 >> 1) & 4)));
    }
    func_80002268(p - 0x604);
}
