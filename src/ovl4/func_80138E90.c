#include "common.h"

#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159998 ((char *)(D_80159990 + 0x8))
#define D_801599A4 ((char *)(D_80159990 + 0x14))
#define D_801599A8 ((char *)(D_80159990 + 0x18))
#define D_80159A30 ((char *)(D_80159990 + 0xA0))
#define D_80159A7A (*(u8 *)(D_80159990 + 0xEA))
#else
extern char D_80159998[];
extern char D_801599A4[];
extern char D_801599A8[];
extern char D_80159A30[];
extern u8 D_80159A7A;
#endif

s32 func_80138E90(u8 *arg0) {
    s32 i = 0;
    s32 neg = -1;
    s32 off;
    s32 t;
    u8 *p;
    p = &D_80159A7A;
    off = 0;
    do {
        if (*(s16 *)(D_80159A30 + off) != neg && *(s32 *)(D_80159998 + off) == *(s16 *)(arg0 + 0x9E)) {
            t = *(s32 *)(D_801599A4 + off);
            if (t < 0x7C) {
                if (t >= 0x79) {
                    if ((*p & 2) && (u32)(*(s32 *)(D_801599A8 + off) - 2) < 2 && !(*p & 1)) {
                        *p |= 0x10;
                        return 1;
                    }
                }
            }
        }
        p += 0x358;
        i++;
        off += 0x358;
    } while (i < 4);
    return 0;
}
