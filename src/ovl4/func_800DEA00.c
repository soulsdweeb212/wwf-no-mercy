#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 */
extern void func_80003BD0(void *, s32);
#endif
extern u8 D_80154638[];
#ifdef TARGET_PC /* on PC, port.h's SpritePair: the addresses of a picture and a palette */
extern SpritePair D_801549D8[];
extern SpritePair D_801549F8[];
#else
extern char *D_801549D8[];
extern char *D_801549F8[];
#endif

void func_800DEA00(u8 arg0) {
#ifdef TARGET_PC /* on PC, all 16 bytes that func_80003BD0 writes (port.h's ResDesc) */
    struct { s32 a, b; u32 len; s32 d; } sp;
    _Static_assert(sizeof(sp) == sizeof(ResDesc) && offsetof(ResDesc, size) == 8, "sp must follow ResDesc");
#else
    struct { s32 a, b; u32 len; } sp;
#endif
    u32 i;
    s32 *dst;
    s32 *src;
    func_80003BD0(&sp, 0x348);
    sp.len -= 8;
#ifdef TARGET_PC
    dst = (s32 *)(D_801549D8[arg0].tex + 8);
    src = (s32 *)(D_801549F8[D_80154638[arg0 * 12] >> 1].tex + 8);
#else
    dst = (s32 *)(D_801549D8[arg0 * 2] + 8);
    src = (s32 *)(D_801549F8[(D_80154638[arg0 * 12] >> 1) * 2] + 8);
#endif
    for (i = 0; i < (sp.len >> 2); i++) {
        *dst++ = *src++;
    }
}
