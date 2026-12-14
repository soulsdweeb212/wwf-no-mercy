#include "common.h"

#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_801599A4 ((char *)(D_80159990 + 0x14))
#define D_80159A12 ((char *)(D_80159990 + 0x82))
#define D_80159A30 ((char *)(D_80159990 + 0xA0))
#define D_80159A8C ((char *)(D_80159990 + 0xFC))
#else
extern char D_801599A4[];
extern char D_80159A12[];
extern char D_80159A30[];
extern char D_80159A8C[];
#endif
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
