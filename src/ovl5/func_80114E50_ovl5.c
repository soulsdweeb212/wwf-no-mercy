#include "common.h"

typedef struct { u8 v[21]; } Ids;
typedef struct { char *v[21]; } Names;

s32 func_8003D7C0(char *);
void bcopy(void *, void *, s32);
extern Ids D_8014C5B8;
extern Names D_8014C6B4;
extern char D_8014C708[];
extern s32 D_8015040C;

/* The arg0-th weapon that is not in the list arg3 (arg2 entries): writes its id, then its name. */
void func_80114E50_ovl5(s32 arg0, u8 *arg1, s32 arg2, s16 *arg3) {
    Ids ids = D_8014C5B8;
    Names names = D_8014C6B4;
    s32 i;
    s32 j;

    if (arg0 < 0 || arg0 >= 21) {
        *arg1 = 0xFF;
        bcopy(D_8014C708, arg1 + 1, func_8003D7C0(D_8014C708) + 1);
    } else {
        for (i = 0; i < 21; i++) {
            for (j = 0; j < arg2; j++) {
                if (ids.v[i] == arg3[j]) {
                    break;
                }
            }
            if (j == arg2) {
                arg0--;
                if (arg0 < 0) {
                    break;
                }
            }
        }
        *arg1 = ids.v[i];
        bcopy(names.v[i], arg1 + 1, func_8003D7C0(names.v[i]) + 1);
    }
}
