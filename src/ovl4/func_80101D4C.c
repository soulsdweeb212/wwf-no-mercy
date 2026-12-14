#include "common.h"

s32 func_8012DFF4();
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(f32 *, void *);
#endif
#ifdef TARGET_PC
/* PC: D_80145D74 names an address before the object at D_80145E58, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_80145E58[];
#define D_80145D74 ((char *)((uptr)D_80145E58 - 0xE4))
#else
extern char D_80145D74[];
#endif
extern s32 D_80159628;
extern char *D_8016B8E8;

s32 func_80101D4C(void) {
    f32 p[3];
    s32 v;
    s32 r;

    if (D_80159628 >= 0x15) {
        p[0] = *(f32 *)(D_8016B8E8 + 0xFC);
        p[2] = *(f32 *)(D_8016B8E8 + 0x104);
        p[1] = 0;
        if ((u32)(D_80159628 - 0x15) < 4U) {
            return func_8012E1E4(p, D_80145D74 + D_80159628 * 0xC);
        }
    } else {
        if (func_8012E0F0(*(f32 *)(D_8016B8E8 + 0xFC)) <= 180.0f) {
            return 4;
        }
        r = 5;
        if (*(f32 *)(D_8016B8E8 + 0xFC) < 0.0f) {
            r = 3;
        }
        return r;
    }
    v = func_8012DFF4();
    return v % 8;
}
