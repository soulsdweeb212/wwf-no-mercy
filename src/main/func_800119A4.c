/* func_800119A4: builds, once, the table D_8006A220 of the first four bytes of the resources 0x2DD9 to 0x4473.
 * Suggested name: buildResourceHeaderTable().
 *
 *     if (D_80047FF4 != 0) {
 *         D_8006A220 = func_800007D4(0x5A6C);  buf = func_800007D4(4);
 *         for (i = 0; i < 0x169B; i++) {
 *             func_80003BD0(&info, 0x2DD9 + i);  func_8000062C(info.a, buf, 4);    4 bytes from the resource's ROM data
 *             D_8006A220[i] = {buf's first u16, buf's second u16};
 *         }
 *         func_8000093C(buf);  D_80047FF4 = 0;
 *     }
 *
 * The four bytes are read as the ROM stores them, also for a compressed resource. The readers index the table by
 * resource id - 0x2DD9: func_80011A54 returns the second u16, func_80011A78 the low 10 bits of the first times a
 * float, func_80011AC0 its top 6 bits, func_80011BD8 its low 10 bits times 4. The port notes call it the animation
 * table (PortPlanNoMercy.md, 8.2) and found that a match reads through a NULL pointer without it; what the resources
 * are was not checked here. Only caller: overlay 1's func_800D997C_ovl1. */
#include "common.h"

extern s32 D_80047FF4;
extern struct P4 { u16 a, b; } *D_8006A220;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000062C, func_800007D4, func_8000093C and func_80003BD0 */
extern s32 func_8000062C(s32, void *, s32);
extern void *func_800007D4(s32);
extern s32 func_8000093C(void *);
extern s32 func_80003BD0(s32 *, s32);
#endif

void func_800119A4(void) {
    s32 sp10[4];
    u32 i;
    struct P4 *p;
    if (D_80047FF4 != 0) {
        D_8006A220 = func_800007D4(0x5A6C);
        p = func_800007D4(4);
        for (i = 0; i < 0x169B; i++) {
            func_80003BD0(sp10, (i + 0x2DD9) & 0xFFFF);
            func_8000062C(sp10[0], p, 4);
#ifdef TARGET_PC
            /* PC: these bytes come straight from the ROM, not through func_80003C94, so nothing has turned them into
             * the PC's byte order. The table holds plain numbers. */
            D_8006A220[i].a = READ_BE16(&p->a);
            D_8006A220[i].b = READ_BE16(&p->b);
#else
            D_8006A220[i].a = p->a;
            D_8006A220[i].b = p->b;
#endif
        }
        func_8000093C(p);
        D_80047FF4 = 0;
    }
}
