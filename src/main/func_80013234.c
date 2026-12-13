#include "common.h"

typedef struct { s32 a; s32 b; s32 c; u8 d[0x70]; } E7C;
typedef struct { u8 pad[2]; u8 n; u8 pad2[5]; s32 list[0x2E]; } G;
extern G D_80069F20[];
extern E7C D_800A1130[][23];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800135D0 */
s32 func_800135D0(s32, void *, void *);
#endif

void func_80013234(s16 a) {
    u32 i;
    s32 v = D_80069F20[a].list[D_80069F20[a].n];
    for (i = 1; i < 20; i++) {
        v = func_800135D0(v, &D_800A1130[a][i], D_800A1130[a][i].d);
    }
}
