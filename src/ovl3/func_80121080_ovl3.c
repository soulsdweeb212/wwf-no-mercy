#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x61];
    u8 unk61;
} Obj;

#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), which func_80120D98_ovl3 takes by its address, as its definition does. */
void func_80120D98_ovl3(Gfx **, Obj *, s32, s32, s32);
#else
void func_80120D98_ovl3(s32 *, Obj *, s32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64 (func_80120D98_ovl3 writes a whole pointer through &g). */
void func_80121080_ovl3(Gfx **arg0, Obj *arg1) {
    Range x; /* unused */
    Range y;
    Gfx *g;

    g = *arg0;
    func_80120D98_ovl3(&g, arg1, arg1->unk61, 0, 0);
    *arg0 = g;
}
#else
void func_80121080_ovl3(s32 *arg0, Obj *arg1) {
    Range x; /* unused */
    Range y;
    s32 g;

    g = *arg0;
    func_80120D98_ovl3(&g, arg1, arg1->unk61, 0, 0);
    *arg0 = g;
}
#endif
