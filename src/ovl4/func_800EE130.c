#include "common.h"

#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((u8 *)(D_80159990 + 0xA0))
#define D_801599A4 ((u8 *)(D_80159990 + 0x14))
#define D_801599A8 ((u8 *)(D_80159990 + 0x18))
#else
extern u8 D_80159A30[], D_801599A4[], D_801599A8[];
#endif
#define F16(o) (*(s16 *)(D_80159A30 + (o)))
#define F32(a, o) (*(s32 *)((a) + (o)))

u16 func_800EE130(void) {
    s32 i;
    u16 r = 0;
    for (i = 3; i >= 0; i--) {
        s32 off = i * 0x358;
        r <<= 1;
        if (F16(off) != -1) {
            if (F32(D_801599A4, off) == 0xC4) r |= 1;
        }
    }
    for (i = 3; i >= 0; i--) {
        s32 off = i * 0x358;
        r <<= 1;
        if (F16(off) != -1) {
            if (F32(D_801599A4, off) == 0xBD && F32(D_801599A8, off) == 3) r |= 1;
        }
    }
    return r;
}
