#include "common.h"

extern short func_80003EB0(short, short);
extern short func_80003F84();
extern int func_80004054(int);
extern int func_800044D8(short);
extern int bcopy(int, void *, int);
extern int D_80062C20;
extern short D_80062EA8;
extern short D_80062EAA;
extern char D_80062EB0[];

short func_8000461C(short arg0, short arg1, short arg2) {
    short s1;

    bcopy(D_80062C20 + arg0 * 0x78, D_80062EB0, 0x78);
    D_80062EA8 = arg1;
    D_80062EAA = arg0;
    for (;;) {
        s1 = func_80003F84();
        if (s1 == -1) break;
        if (!(s1 & 0x7F)) {
            if (func_80003EB0(arg2, s1) >= 4) {
                s1 = -1;
                break;
            }
            if (func_800044D8(s1) == -1) {
                s1 = -1;
                break;
            }
        }
        if (func_80004054(s1) != -1) break;
    }
    return s1;
}
