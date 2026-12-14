#include "common.h"

#ifndef TARGET_PC /* on PC, D_800A8BD4 is byte 0x254 of D_800A8980's first row (port_decls.h) */
extern u8 D_800A8BD4[];
#endif
s32 func_8001A948(s16 arg0);

#ifdef TARGET_PC
/* PC: a command is port.h's Gfx. */
typedef Gfx G;
#else
typedef struct { u32 w0, w1; } G;
#endif
extern u16 D_80047EB2;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AEE0 */
void func_8001AEE0(G *arg0);
#endif

struct E { u8 p0[2]; s16 x; u8 p1[11]; u8 y; };
#ifdef TARGET_PC
/* PC: the record is a model part (port.h's ModelPart); e is its vertices' address. */
struct V { u8 pad[2]; s8 n; u8 pad2[offsetof(ModelPart, vtx) - 3]; struct E *e; };
#else
struct V { u8 pad[2]; s8 n; u8 pad2[0x11]; struct E *e; };
#endif
void func_8001AF80(struct V *arg0, s8 arg1, s32 arg2) {
    s8 i = 0;
    struct E *e = arg0->e;
    if (arg0->n > 0) {
        do {
            s16 t = e->x;
            if (t >= 0x213) {
                e->x = arg2 + 0x21C;
            } else if (t >= 0x1A5) {
                e->x = arg2 + 0x1AE;
            } else if (t >= 0x137) {
                e->x = arg2 + 0x140;
            } else if (t >= 0xBF) {
                e->x = arg2 + 0xC8;
            } else {
                e->x = arg2 + 0x5A;
            }
            i++;
            e->y = arg1;
            e++;
        } while (i < arg0->n);
    }
}
