#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x11A];
    s16 unk11A;
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Work;

extern Work D_800A10E4;

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry; D_80158FA4 is a place inside other objects (docs/port.md, "Names
 * inside other objects"). */
typedef MenuEntry Part;
#define D_80158FA4 (D_80158360[10].unk14)
#else
typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    u8 pad48[0x40];
} Part;
#endif

#ifndef TARGET_PC /* on PC, a place inside another object (above) */
extern Part *D_80158FA4; /* D_80158360[10].unk14 */
#endif

void func_8010FD48_ovl3(s16 (*pos)[2]) {
    Part *p = &D_80158FA4[1];
    s32 dx;
    s32 dy;
    s32 d;
    s32 x;
    s32 y;

    dx = pos[0][0] - pos[1][0];
    if (dx < 0) {
        dx = -dx;
    }
    dy = pos[0][1] - pos[1][1];
    if (dy < 0) {
        dy = -dy;
    }
    d = (dx + dy) * D_800A10E4.unk28 / 256;
    if (d < dx) {
        x = pos[0][0] - (pos[0][0] - pos[1][0]) * d / dx;
        y = pos[0][1];
    } else {
        x = pos[1][0];
        y = pos[0][1] - (pos[0][1] - pos[1][1]) * (d - dx) / dy;
    }
    p->unk40 = D_800A9478.unk11A + x;
    p->unk44 = y + 24.0;
}
