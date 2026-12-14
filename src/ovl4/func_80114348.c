#include "common.h"

typedef struct { char p[0x114]; } G;
typedef struct { u8 a; char p[0x357]; } H;
#ifdef TARGET_PC
/* PC: D_80097FE2 is inside the object at D_80097FE0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80097FE0[];
#define D_80097FE2 ((char *)(D_80097FE0 + 0x2))
#else
extern char D_80097FE2[];
#endif
extern int D_80097EC0;
extern u8 D_8009ED20[];
extern char D_8009FE70[];
#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A88 ((H *)(D_80159990 + 0xF8))
#define D_80159A89 ((H *)(D_80159990 + 0xF9))
#else
extern H D_80159A88[];
extern H D_80159A89[];
#endif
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
