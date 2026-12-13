#include "common.h"

typedef struct { s32 a; s32 b; s32 c; u8 d[0x70]; } E7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80069F20 and its record */
typedef struct { u8 pad[2]; u8 n; u8 pad2[5]; s32 list[0x2E]; } G;
extern G D_80069F20[];
#endif
extern E7C D_800A1130[][23];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800135D0 */
s32 func_800135D0(s32, void *, void *);
#endif

void func_80013234(s16 a) {
    u32 i;
#ifdef TARGET_PC
    /* PC: v is an address; the list is the record's two buffers. */
    u8 *v = D_80069F20[a].buf[D_80069F20[a].cur];
#else
    s32 v = D_80069F20[a].list[D_80069F20[a].n];
#endif
    for (i = 1; i < 20; i++) {
#ifdef TARGET_PC
        /* PC: the record starts with three floats. */
        v = func_800135D0(v, (f32 *)&D_800A1130[a][i], D_800A1130[a][i].d);
#else
        v = func_800135D0(v, &D_800A1130[a][i], D_800A1130[a][i].d);
#endif
    }
}
