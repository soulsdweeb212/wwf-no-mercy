#include "common.h"



typedef struct { s32 p; u16 a; u16 b; s16 c; s8 x; s8 y; } P;
extern P D_8009EDA0[];
#ifdef TARGET_PC
/* PC: D_8010663E, D_80106640, D_80106642 and D_80106643 are fields of D_80106638 (port_decls.h's PadRecord), and
 * D_8010663C[0], [1] and [2] its three button fields (docs/port.md, "Names inside other objects"). */
extern u16 D_80106646[];
#define D_8010663E D_80106638.pressed
#define D_80106640 D_80106638.unk8
#define D_80106642 D_80106638.stickX
#define D_80106643 D_80106638.stickY
#else
extern u16 D_8010663C[], D_80106646[];
extern u16 D_8010663E, D_80106640;
extern s8 D_80106642, D_80106643;
#endif
extern s32 D_800F2954;

/* func_800DA7A4_ovl1 - name: mergeMenuPads(mode)
 *
 * Makes overlay 1's controller record D_80106638 the sum of the first players' controllers: the buttons held, newly
 * pressed and repeating (D_80106646[port]) of each are ORed together, and of the sticks the one pushed furthest on
 * each axis wins. Four controllers for mode 5, two otherwise, at most as many as answer (D_800F2954).
 *
 * Terms:
 *   controller record   12 bytes: +0 the address of the port's status record (main's D_8009EDA0 only), +4 the
 *                       buttons held, +6 those pressed since the last frame, +8 those repeating while held
 *                       (D_80106638) or released (D_8009EDA0), +0xA and +0xB the stick's x and y.
 */
void func_800DA7A4_ovl1(s32 mode) {
    s32 ymin = 0, ymax = 0, xmin = 0, xmax;
    s32 i, n, v;
    D_80106640 = 0;
    D_8010663E = 0;
#ifdef TARGET_PC
    /* PC: the held buttons (see above). */
    D_80106638.held = 0;
#else
    D_8010663C[0] = 0;
#endif
    xmax = 0;
    if (mode == 5) {
        n = D_800F2954;
        if (n >= 5) {
            n = 4;
        }
    } else {
        n = D_800F2954;
        if (n >= 3) {
            n = 2;
        }
    }
    for (i = 0; i < n; i++) {
#ifdef TARGET_PC
        /* PC: the three button fields of D_80106638 (see above). */
        D_80106638.held |= D_8009EDA0[i].a;
        D_80106638.pressed |= D_8009EDA0[i].b;
        D_80106638.unk8 |= D_80106646[i];
#else
        D_8010663C[0] |= D_8009EDA0[i].a;
        D_8010663C[1] |= D_8009EDA0[i].b;
        D_8010663C[2] |= D_80106646[i];
#endif
        v = D_8009EDA0[i].x;
        if (xmax < v) {
            xmax = v;
        }
        if (v < xmin) {
            xmin = v;
        }
        v = D_8009EDA0[i].y;
        if (ymax < v) {
            ymax = v;
        }
        if (v < ymin) {
            ymin = v;
        }
    }
    if (-xmin < xmax) {
        D_80106642 = xmax;
    } else {
        D_80106642 = xmin;
    }
    if (-ymin < ymax) {
        D_80106643 = ymax;
    } else {
        D_80106643 = ymin;
    }
}
