#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A690, func_8000B530 and D_80047E90 */
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
#endif
extern u8 D_800980BC[];
extern s32 func_80007E40(u8);
extern u8 D_80045880[], D_800458C0[], D_80064260[], D_80065060[], D_80065E60[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A830 */
u8 *func_8000A830(void);
#endif

s32 func_80008630(s32 c);

u8 *func_800084E0(u8 *a, s32 f);

s32 func_80008594(u8 *a, s32 f) {
    u8 *p;
    s32 lo, hi;
    if (f & 0x8000) {
        if (f & 4) return 0x18;
        p = func_800084E0(a, f);
        if (p == 0) return 6;
        lo = p[0];
        hi = p[1];
        if (hi < lo) return 6;
        return hi - lo + 1;
    }
    if (f & 0x4000) return 8;
    if (f & 4) return 0xE;
    p = func_800084E0(a, f);
    if (p == 0) return 4;
    lo = p[1] >> 4;
    hi = p[1] & 0xF;
    if (hi < lo) return 4;
    return hi - lo + 1;
}
