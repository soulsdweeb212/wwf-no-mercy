#include "common.h"

extern char D_801599A4[];
extern char D_80159A12[];
extern char D_80159A30[];
extern char D_80159A8C[];
extern int func_8012EC28(void *);
int func_800EE69C(void) {
    int i = 0;
    int m1 = -1;
    int two = 2;
    int c5 = 0xC5;
    char *p = D_80159A8C;
    int off = 0;
    do {
        if (*(short *)(D_80159A30 + off) != m1 && (*(unsigned short *)(D_80159A12 + off) & 0x400) && func_8012EC28(p) == two) {
            if (*(int *)(D_801599A4 + off) == c5) return 2;
            return 1;
        }
        p += 0x358;
        i++;
        off += 0x358;
    } while (i < 4);
    return 0;
}
