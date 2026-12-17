#include "common.h"

#ifdef TARGET_PC
/* PC: the definition's parameters: two s32, the first of which the N64 caller passes as a u16. */
s32 func_800EBE94_ovl1(s32, s32);
#else
s32 func_800EBE94_ovl1(u16, s32, s32);
#endif
extern u16 D_800F8C04[];

/* func_800EBEF8_ovl1 - name: findPartner(code, which)
 *
 * Looks code (a wrestler's code: id in the low 12 bits, costume above; 0x704 keeps one more bit) up in the pairs of
 * D_800F8C04 and returns the second of the pair. At the end of the table (key 0) it returns the default after it,
 * pv[2], unless func_800EBE94_ovl1(default, which) finds it among the wrestlers in use, then pv[0].
 *
 * Worth knowing:
 *   - "Partner" is inferred (func_800ED28C_ovl1 uses it for the second wrestler of a team).
 *   - The N64 also passes the key as a third argument, which func_800EBE94_ovl1 never reads.
 */
u16 func_800EBEF8_ovl1(s32 arg0, s32 arg1) {
    u16 *pk = D_800F8C04;
    u16 *pv;
    s32 key = arg0 & 0xFFF;

    if (key == 0x704) {
        arg0 &= 0x1FFF;
    } else {
        arg0 = key;
    }
    pv = pk + 1;
    while (1) {
        if (*pk == 0) {
#ifdef TARGET_PC
            /* PC: the N64 also passes key, which func_800EBE94_ovl1 never reads (it takes two parameters). */
            if (func_800EBE94_ovl1(*pv, arg1) == 0) {
#else
            if (func_800EBE94_ovl1(*pv, arg1, key) == 0) {
#endif
                return pv[2];
            }
            break;
        }
        if (*pk == arg0) {
            break;
        }
        pk += 2;
        pv += 2;
    }
    return *pv;
}
