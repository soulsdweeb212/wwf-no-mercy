#include "common.h"

s32 func_800EE064(void);
extern s32 D_80097EC0;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_801599A4 ((char *)(D_80159990 + 0x14))
#define D_80159A30 ((char *)(D_80159990 + 0xA0))
#else
extern char D_801599A4[];
extern char D_80159A30[];
#endif
extern u8 D_8016B598;
extern u8 D_8016B599;
extern u16 D_8016B650;

s32 func_800ED9C4(void) {
    s32 i;
    s32 off;
    s32 v;
    s32 none;
    s32 be;
    if (D_8016B599 & 0x40) return 1;
    if (D_8016B598 & 2) return 1;
    if ((D_8016B650 & 0x800) && !(D_80097EC0 & 0x21000)) return 1;
    if (func_800EE064()) return 1;
    i = 0;
    none = -1;
    be = 0xBE;
    off = 0;
    do {
        if (*(s16 *)(D_80159A30 + off) != none) {
            v = *(s32 *)(D_801599A4 + off);
            if (v != 0xD0 && v != 0xD1) {
                if (v == be) return 1;
            } else {
                return 1;
            }
        }
        i++;
        off += 0x358;
    } while (i < 4);
    return 0;
}
