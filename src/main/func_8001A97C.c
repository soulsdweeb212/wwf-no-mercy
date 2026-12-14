#include "common.h"

struct T { s16 pad[4]; s16 v; };
extern struct T *D_8004918C[];
s32 func_8001A97C(s8 arg0) {
    return (D_8004918C[arg0]->v == 0) << 6;
}

struct U { u8 pad[0x1AC]; u8 f; u8 pad2[0x270 - 0x1AD]; };
#ifndef TARGET_PC /* on PC, D_800A8BD4 is byte 0x254 of D_800A8980's first row (port_decls.h) */
extern u8 D_800A8BD4[];
#endif

extern u16 D_80047EB2;

struct V { u8 pad[2]; s8 n; u8 pad2[0x11]; u8 *p; };
