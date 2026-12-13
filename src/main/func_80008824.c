/* func_80008824: the costume number for a name code, the companion of func_80008720. Suggested name:
 * nameCodeCostume(code).
 *
 *     'P' or 'p', any character, digit d:  D_800A8958[d == '0' ? D_8004597C : (d - '1') & 3]
 *     'C' or 'c', any character, digit d:  (D_800BD900[d == '0' ? 0 : (d - '1') & 7] >> 12) & 3
 *     anything else:                       0
 *
 * D_800A8958 holds each man's costume (notes/facts_ovl3/a1.md); an entry of D_800BD900 has an id in its low 12 bits
 * (func_80008720) and this number in bits 12 and 13. Callers: func_800088D4 and func_80008968, which pass the result
 * to func_8000A888 with the id. The file declares func_80008A58 and D_80069660 without using them. */
#include "common.h"

extern u8 D_80069660;
extern s32 D_8004597C;
extern s32 D_800A8958[];
extern u16 D_800BD900[];

s32 func_80008A58(u8 c);

s32 func_80008824(u8 *p) {
    s32 i;
    switch (p[0]) {
    case 'P':
    case 'p':
        if (p[2] == '0') i = D_8004597C;
        else i = (p[2] - '1') & 3;
        return D_800A8958[i];
    case 'C':
    case 'c':
        if (p[2] == '0') i = 0;
        else i = (p[2] - '1') & 7;
        return (D_800BD900[i] >> 12) & 3;
    }
    return 0;
}
