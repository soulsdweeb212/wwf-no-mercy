#include "common.h"

typedef struct { char p[0x114]; } G;
typedef struct { u8 a; char p[0x357]; } H;
extern char D_80097FE2[];
extern int D_80097EC0;
extern u8 D_8009ED20[];
extern char D_8009FE70[];
extern H D_80159A88[];
extern H D_80159A89[];
extern short D_8016B570[];
extern void func_8013CB38();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013CBAC */
extern void func_8013CBAC();
#endif

void func_80114348(void) {
    int i, j, sum;
    for (i = 0; i < 4; i++) {
        if (D_8016B570[i] != -1) {
            if (D_80097EC0 & 0x4000) {
                if (D_80097EC0 & 0x4000000) {
                    sum = 0;
                    for (j = 0; j < i; j++) sum += D_8009ED20[4 + j];
                    D_80159A88[i].a = sum;
                    D_80159A89[i].a = D_8009ED20[4 + i] + sum;
                } else {
                    D_80159A88[i].a = i;
                }
                func_8013CB38(i, (G *)(D_80097FE2 + 0xBA) + D_80159A88[i].a);
                func_8013CBAC(i, (G *)(D_80097FE2 + 2) + D_80159A88[i].a, D_8009FE70 + 8 + i * 0x40);
            } else {
                func_8013CB38(i, (G *)(D_80097FE2 + 0xBA) + i);
                func_8013CBAC(i, (G *)(D_80097FE2 + 2) + i, D_8009FE70 + 8 + i * 0x40);
            }
        }
    }
}
