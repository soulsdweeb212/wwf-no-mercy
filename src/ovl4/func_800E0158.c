#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80153788 and D_80153868, whose fields these are */
extern s32 *D_8015379C;
extern s32 *D_8015387C;
#endif
extern s16 D_80153A84;

void func_800E0158(void) {
    s32 flags;

#ifdef TARGET_PC
    flags = D_80153788.work->key;
#else
    flags = *D_8015379C;
#endif
    if (!(flags & 0x80) && (D_80153A84 < 3)) {
#ifdef TARGET_PC
        D_80153788.work->key = flags | 0x80;
        D_80153868.work->key |= 0x80;
#else
        *D_8015379C = flags | 0x80;
        *D_8015387C |= 0x80;
#endif
    }
}
