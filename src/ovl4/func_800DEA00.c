#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 */
extern void func_80003BD0(void *, s32);
#endif
extern u8 D_80154638[];
extern char *D_801549D8[];
extern char *D_801549F8[];

void func_800DEA00(u8 arg0) {
    struct { s32 a, b; u32 len; } sp;
    u32 i;
    s32 *dst;
    s32 *src;
    func_80003BD0(&sp, 0x348);
    sp.len -= 8;
    dst = (s32 *)(D_801549D8[arg0 * 2] + 8);
    src = (s32 *)(D_801549F8[(D_80154638[arg0 * 12] >> 1) * 2] + 8);
    for (i = 0; i < (sp.len >> 2); i++) {
        *dst++ = *src++;
    }
}
