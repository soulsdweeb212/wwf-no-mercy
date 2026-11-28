#include "common.h"

extern float func_8000567C(float);
extern short func_8001EB04(void);
extern double D_80055C40;
extern double D_80055C48;
extern unsigned char D_80097FD8;
extern short D_800A8968;

int func_800147DC(float a, float b) {
    double c;
    if (D_80097FD8 == 3) {
        c = D_80055C40;
        if (func_8000567C(a) < c) {
            if (func_8000567C(b) < c) {
                if (D_800A8968 < 10 || func_8001EB04() != 0) {
                    return 1;
                }
            }
        }
        return 0;
    } else {
        c = D_80055C48;
        if (func_8000567C(a) < c) {
            if (func_8000567C(b) < c) {
                if (D_800A8968 < 10 || D_800A8968 == 30) {
                    return 1;
                }
            }
        }
        return 0;
    }
}
