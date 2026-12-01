#include "common.h"

extern s8 D_80158168;
extern u16 D_801595B2;
s32 func_801091F0_ovl3(void);
void func_80118F78_ovl3(s32 *, s32, s32);

void func_80118E4C_ovl3(s32 *arg0, s32 arg1) {
    s32 g;

    g = *arg0;
    switch (func_801091F0_ovl3()) {
    case 0:
    case 4:
    case 5:
    case 6:
        func_80118F78_ovl3(&g, arg1, 0);
        break;
    case 1:
        func_80118F78_ovl3(&g, arg1, 1);
        break;
    case 7:
        func_80118F78_ovl3(&g, arg1, 3);
        break;
    case 3:
        switch (arg1) {
        case 0x15:
            if (D_80158168 == 0) {
                break;
            }
        case 5:
        case 7:
        case 9:
        case 12:
            func_80118F78_ovl3(&g, arg1, 2);
            break;
        }
        break;
    case 2:
        if (D_801595B2 == 1) {
            switch (arg1) {
            case 7:
            case 12:
            case 0x15:
                func_80118F78_ovl3(&g, arg1, 4);
                break;
            }
        }
        break;
    }
    *arg0 = g;
}
