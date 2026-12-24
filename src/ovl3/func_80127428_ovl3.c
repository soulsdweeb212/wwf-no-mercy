#include "common.h"

#ifdef TARGET_PC
/* PC: D_80104D0A, D_80104D0C and D_80104D0E are numbers 1 to 3 of the six u16 at D_80104D08 (0xC bytes;
 * func_8014434C_ovl3 writes the sixth), the only variable there. D_80104D08 is declared whole so that they lie inside
 * the declared object (the sanitizers check that); its first number is [0]. */
extern u16 D_80104D08[6];
#define D_80104D0A D_80104D08[1]
#define D_80104D0C D_80104D08[2]
#define D_80104D0E D_80104D08[3]
#else
extern u16 D_80104D08;
extern u16 D_80104D0A;
extern u16 D_80104D0C;
extern u16 D_80104D0E;
#endif

s32 func_80127428_ovl3(s32 arg0) {
#ifdef TARGET_PC
    /* PC: the first number is [0], as above. */
    if (D_80104D08[0] == arg0) {
        return 4;
    }
#else
    if (D_80104D08 == arg0) {
        return 4;
    }
#endif
    if (D_80104D0A == arg0) {
        return 5;
    }
    if (D_80104D0C == arg0) {
        return 6;
    }
    if (D_80104D0E == arg0) {
        return 7;
    }
    return -1;
}
