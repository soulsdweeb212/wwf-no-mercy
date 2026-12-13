#include "common.h"

typedef struct {
    int id; int state; char p8[4]; u16 c; s16 e; char p10[0x14]; int f24; char p28[0x26]; s16 f4E;
} S;
extern S *D_8015A6F0;
extern char *D_8016B8E8;
extern int D_800A9950;
extern u8 D_80162A80;
extern int D_8016B594;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4();
#endif
extern int func_80100850();

void func_801006E0(void) {
    S *a = D_8015A6F0;
    switch (a->state) {
    case 0:
        if (a->id == 0x17) {
            if (func_80100850()) {
                func_800FCEB4(0x13);
                break;
            }
        }
        D_8015A6F0->state++;
        break;
    case 1:
        switch (a->f24) {
        case 1:
            if (a->id == 0x17 && a->f4E < 10 && (*(u8 *)(D_8016B8E8 + 0xEE) & 4)) {
                a->c = 0xC000;
            } else {
                D_8015A6F0->c = 0x8000;
            }
            break;
        case 0x39:
            a->state = 2;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 2:
        if (a->f24 == 0x39) {
            if ((*(u16 *)(D_8016B8E8 + 0x82) & 4) && !(D_800A9950 & 0x4000) && (D_80162A80 & 1) && D_8016B594 < 3)
                a->e = 0x10;
        } else {
            func_800FCEB4(0);
        }
        break;
    }
}
