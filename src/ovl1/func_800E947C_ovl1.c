#include "common.h"

void func_800E4BEC_ovl1(void);
void func_800E4C60_ovl1(s32);
void func_800E4DD8_ovl1(void);
void func_800E4F80_ovl1(s32);
void func_800E511C_ovl1(void);
s32 func_800E51C8_ovl1(void);
s32 func_800E543C_ovl1(s32);
void func_800E91D0_ovl1(s32);
extern s32 D_8009ED18;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;
extern s32 D_80104BF0;
extern s32 D_80104BF4;
extern s32 D_80104BF8;
extern s32 D_80104C00;
extern s32 D_80104C04;
#ifdef TARGET_PC
/* PC: D_8010663C, D_8010663E and D_80106640 are fields of overlay 1's controller record D_80106638
 * (port_decls.h's PadRecord; docs/port.md, "Names inside other objects"). */
#define D_8010663C D_80106638.held
#define D_8010663E D_80106638.pressed
#define D_80106640 D_80106638.unk8
#else
extern u16 D_8010663C;
extern u16 D_8010663E;
extern u16 D_80106640;
#endif

void func_800E947C_ovl1(void) {
    s32 r;
    s32 old;

    D_80104BF8 = 0;
    r = func_800E543C_ovl1(0);
    if (r != D_80104BF4) {
        func_800E4BEC_ovl1();
        D_80104BF4 = r;
        if (((r == 10) | (r == 3)) || ((r == 4) | (r == 11))) {
            D_800A872C = 0x47;
            D_800A9418 = -2;
            D_8009ED18 = 0;
            D_800A93C4 = r | 0x100;
            return;
        }
        func_800E511C_ovl1();
        func_800E4F80_ovl1(D_80104BF8);
        if (func_800E51C8_ovl1() != 0) {
            D_800A93C4 = 0;
        } else {
            D_800A93C4 = -1;
        }
    }
    D_80104C04 = 1;
    if (D_8010663E & 0x8000) {
        D_80104C00 = 0x405;
        if (D_800A93C4 == -1) {
            D_800A872C = 0x55;
            D_8009ED18 = 0;
        } else {
            if (D_800A93C4 == -2) {
                D_800A872C = 0x54;
                D_80104BF0 = 1;
            } else {
                D_800A872C = 0x53;
                D_80104BF0 = 1;
            }
        }
    } else if (D_8010663E & 0x5000) {
        if (D_800A93C4 != -1) {
            D_80104C00 = 0x406;
        }
        D_800A93C4 = -1;
        if (D_8010663C & 0x2000) {
            func_800E4C60_ovl1((D_8010663C >> 4) & 1);
            func_800E511C_ovl1();
            func_800E4F80_ovl1(D_80104BF8);
        } else if (D_8010663C & 0x20) {
            func_800E4DD8_ovl1();
        }
    } else if (D_80106640 & 0x800) {
        old = D_800A93C4;
        if (old < 0) {
            if (++D_800A93C4 == 0) {
                if (func_800E51C8_ovl1() == 0) {
                    D_800A93C4 = -2;
                } else {
                    D_800A93C4 = func_800E51C8_ovl1() - 1;
                }
            }
        } else {
            if (--D_800A93C4 < 0) {
                D_800A93C4 = -2;
            }
            if (D_800A93C4 >= func_800E51C8_ovl1()) {
                D_800A93C4 = func_800E51C8_ovl1() - 1;
            }
        }
        if (old != D_800A93C4) {
            D_80104C00 = 0x401;
        }
    } else if (D_80106640 & 0x400) {
        old = D_800A93C4;
        if (old < 0) {
            if (--D_800A93C4 == -3) {
                if (func_800E51C8_ovl1() != 0) {
                    D_800A93C4 = 0;
                } else {
                    D_800A93C4 = -1;
                }
            }
        } else {
            D_800A93C4++;
            if (D_800A93C4 >= func_800E51C8_ovl1()) {
                D_800A93C4 = -1;
            }
        }
        if (old != D_800A93C4) {
            D_80104C00 = 0x401;
        }
    }
    func_800E91D0_ovl1(D_8009ED18 & 6);
}
