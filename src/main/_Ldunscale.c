#include "common.h"

/* Originally func_8003F59C (its address name in decompdecomp's split assembly); the name _Ldunscale comes from decompdecomp's symbol list. */

#ifdef TARGET_PC
/* PC: the N64 reads the double at px as four 16-bit words, the most significant first in memory: ps[0] holds the sign,
 * the exponent and the top 4 bits of the mantissa. On the PC the most significant word lies last in memory, so the PC
 * names the words by their place in the number (pc_rules.md 3.10): top is ps[3]. */
short _Ldunscale(short *pex, void *px) {
    unsigned short *ps = (unsigned short *)px;
    unsigned short *top = &ps[3];
    short xchar = (*top & 0x7FF0) >> 4;

    if (xchar == 0x7FF) {
        *pex = 0;
        return (*top & 0xF) || ps[2] || ps[1] || ps[0] ? 2 : 1;
    } else if (xchar > 0) {
        *top = (*top & ~0x7FF0) | 0x3FF0;
        *pex = xchar - 0x3FE;
        return -1;
    } else if (xchar < 0) {
        return 2;
    } else {
        *pex = 0;
        return 0;
    }
}
#else
short _Ldunscale(short *pex, void *px) {
    unsigned short *ps = (unsigned short *)px;
    short xchar = (ps[0] & 0x7FF0) >> 4;

    if (xchar == 0x7FF) {
        *pex = 0;
        return (ps[0] & 0xF) || ps[1] || ps[2] || ps[3] ? 2 : 1;
    } else if (xchar > 0) {
        ps[0] = (ps[0] & ~0x7FF0) | 0x3FF0;
        *pex = xchar - 0x3FE;
        return -1;
    } else if (xchar < 0) {
        return 2;
    } else {
        *pex = 0;
        return 0;
    }
}
#endif
