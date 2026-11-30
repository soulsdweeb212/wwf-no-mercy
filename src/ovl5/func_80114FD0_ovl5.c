#include "common.h"

typedef struct { u8 v[21]; } Ids;
typedef struct { char *v[21]; } Names;

s32 func_8003D7C0(char *);
void bcopy(void *, void *, s32);
extern Ids D_8014C5B8;
extern Names D_8014C6B4;
extern char D_8014C708[];
extern s32 D_8015040C;

/* Writes weapon arg0 (id, then name); returns its place among those not in the list arg3 (arg2 entries). */
s32 func_80114FD0_ovl5(s32 arg0, u8 *arg1, s32 arg2, s16 *arg3) {
    Ids ids = D_8014C5B8;
    Names names = D_8014C6B4;
    s32 i;
    s32 j;
    s32 n;

    n = 0;
    for (i = 0; i < 21; i++) {
        for (j = 0; j < arg2; j++) {
            if (arg3[j] == ids.v[i]) {
                n++;
                break;
            }
        }
        if (arg0 == ids.v[i]) {
            *arg1 = arg0;
            bcopy(names.v[i], arg1 + 1, func_8003D7C0(names.v[i]) + 1);
            return i - n;
        }
    }
    *arg1 = 0;
    bcopy(D_8014C708, arg1 + 1, func_8003D7C0(D_8014C708) + 1);
    D_8015040C = 1;
    return 0;
}
