#include "common.h"

typedef struct {
    char p0[0x1C]; int f1C; int f20; int f24; char p28[0x14]; s16 f3C; char p3e[0xE]; s16 f4C;
} S;
extern S *D_8015A6F0;
extern char *D_80159618;
extern float D_80145EB8[];
extern float D_80145ECC[];
extern double D_8014FDE8;
extern s8 D_8016B93C;
extern s8 D_8016B9E1;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 and func_8012E040 */
extern int func_8012E040();
extern void func_800FCEB4();
#endif

void func_80102404(void) {
    float f;
    int t;
    S *s;
    f = D_80145ECC[D_8016B9E1];
    if (D_8015A6F0->f3C < 0x80) {
        if (D_8015A6F0->f3C > 0x40) {
            if (D_8015A6F0->f1C >= 3) f = f * 1.2;
            else f = f * 1.15;
        } else {
            if (D_8015A6F0->f1C >= 3) f = f * 1.3;
            else f = f * 1.25;
        }
    }
    s = D_8015A6F0;
    t = s->f1C;
    if (t < 7)
        if (t >= 5)
            if (*(u8 *)(D_80159618 + 0xE9) & 8)
                if (s->f4C - s->f3C >= 0x29)
                    f = f * D_8014FDE8;
    f = f * D_80145EB8[D_8016B93C];
    if (func_8012E040((int)((float)D_8015A6F0->f20 * f)))
        *(u16 *)((char *)D_8015A6F0 + 0xE) = 0xC030;
    if (D_8015A6F0->f24 != 6) func_800FCEB4(0);
}
