#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and func_8000A888 */
s8 *func_80007F94(u8 *, s32);
s32 func_8000A888(s16, s16);
#endif
s16 func_80013F8C(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80013FA4 */
s16 func_80013FA4(s16);
#endif
#ifdef TARGET_PC
s32 func_800E1658(u8 *, s32, u8);
#else
s32 func_800E1658(s32, s32, u8);
#endif
s32 func_800E175C(u8);
extern u8 D_801532D0[];
#ifdef TARGET_PC /* on PC, port.h's SpritePair: func_800DDB10 stores a picture's and a palette's address in each */
extern SpritePair D_80155B30[];
#else
struct E { s32 a; s32 b; };
extern struct E D_80155B30[];
#endif

void func_800E1830(s16 arg0) {
    s32 w;
    u8 *p;

    if (func_80013F8C(arg0) > 0) {
        *func_80007F94(D_801532D0, func_8000A888(func_80013F8C(arg0), func_80013FA4(arg0))) = 0;
        w = 0;
        for (p = D_801532D0; *p != 0; p++) {
            w += func_800E175C(*p);
        }
        w = 0x34 - w / 2;
        for (p = D_801532D0; *p != 0; p++) {
#ifdef TARGET_PC
            w = func_800E1658(D_80155B30[arg0].tex, w, *p);
#else
            w = func_800E1658(D_80155B30[arg0].a, w, *p);
#endif
        }
    }
}
