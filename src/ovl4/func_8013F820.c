#include "common.h"

extern char D_801599A4[];
extern char D_801599A8[];
extern char D_80159A30[];
extern char D_80159A5C[];
extern char D_80159A7C[];

s32 func_8013F820(u8 *arg0) {
    s32 t;
    s32 off;
#ifdef TARGET_PC /* on PC, a pointer, as wide as an address */
    char *p;
#else
    s32 p;
#endif
    s32 c0 = -1, c1 = 0x18, c2 = 10, c3 = 0x1C, c4 = 0x74;
#ifdef TARGET_PC
    p = D_801599A4;
#else
    p = (s32)D_801599A4;
#endif
    off = 0;
    do {
        if (*(s16 *)(D_80159A30 + off) != c0 && *(s16 *)(D_80159A5C + off) == *(s16 *)(arg0 + 0xCC)) {
            if (*(s32 *)p == c1) {
                if (*(s32 *)(D_801599A8 + off) < 5) return 0;
            }
            t = *(s32 *)p;
            if (t == c2) return 0;
            if (t == c3) return 0;
            if (t == c4) return 0;
            if (*(u8 *)(D_80159A7C + off) & 8) return 0;
        }
        p += 0x358;
        off += 0x358;
#ifdef TARGET_PC
    } while (p < D_801599A4 + 0xD60);
#else
    } while (p < (s32)D_801599A4 + 0xD60);
#endif
    return 1;
}
