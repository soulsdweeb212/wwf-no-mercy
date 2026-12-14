#include "common.h"

extern int D_80097EC0;
extern struct { int a, b, c; } D_800A10E4;
extern u16 D_8014637C[], D_80146384[];
typedef struct { u16 f0; u8 p2[0x12]; u16 f14; u8 p16[0x53]; u8 b69; u8 p6a[0x2EE]; } E;
#ifdef TARGET_PC
/* PC: D_80159A10 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A10 ((E *)(D_80159990 + 0x80))
extern u8 D_801596C0[];
#else
extern E D_80159A10[];
#endif

int func_80119C28(void) {
    int s[12];
    int i, n, r, m, k;
    for (i = 0; i < 5; i++) {
        s[i] = -1;
        s[i + 6] = -1;
    }
    n = 0;
    k = 0;
    i = 0;
    m = D_800A10E4.c;
    for (; i < 4; i++) {
        if (m & D_8014637C[i]) {
            s[n] = i;
            n++;
        }
        if (m & D_80146384[i]) {
            s[k + 6] = i;
            k++;
        }
    }
    if (n == 0) return -1;
    if (n < 0) return -1;
    if (n < 4) {
        r = s[0];
#ifdef TARGET_PC
        /* PC: s[6] is -1 when no man lost. The N64 then reads the byte before the records that lies at +0x61 of the
         * object at D_801596C0: the second highest byte of the 32-bit number at +0x60. */
        if ((D_80159A10[r].b69 & 8) &&
            !(((s[6] != -1) ? D_80159A10[s[6]].b69 : *(u32 *)(D_801596C0 + 0x60) >> 16) & 8)) r = s[6];
#else
        if ((D_80159A10[r].b69 & 8) && !(D_80159A10[s[6]].b69 & 8)) r = s[6];
#endif
        if (D_80097EC0 & 0x22000) {
            if (!(D_80159A10[s[0]].b69 & 4)) {
                int t = s[0] ^ 1;
                if (!(D_80159A10[t].b69 & 4)) {
                    D_80159A10[t].f14 |= 4;
                }
            }
        }
        return r;
    }
    return -1;
}
