#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Edge;

typedef struct {
    s8 unk0[6];
    s8 unk6[2];
} Pair;

typedef struct {
    u8 pad0[8];
    Pair unk8[1];
} Pairs;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} Ring;

extern Ring D_800A10E4;
extern Game D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A84F8, the rows that the N64 reaches as D_800A84F0.unk8 */
extern Pairs D_800A84F0;
#endif

void func_80147A20_ovl3(s32 *, s8, Edge *);
#ifdef TARGET_PC
/* PC: func_80126124_ovl3 takes the cursor as a Gfx pointer and the part as a pointer, as its definition does. */
void func_80126124_ovl3(Gfx **gfx, void *part, Edge *edge, s32 index, s32 flags);
#else
void func_80126124_ovl3(s32 *, s32, Edge *, s32, s32);
#endif

/* func_801264E8_ovl3 - name: drawFinalBoxes(gfx, part, current, flags)
 *
 * Draws the two boxes of the last round of a bracket of 9 or more (inferred): the entrants of D_800A84F0 + 8's row
 * D_800A9478 + 0x112 - 2, each lit (0x100) when current is that row.
 *
 * Worth knowing:
 *   - It works out a place into x with func_80147A20_ovl3 and passes y, a stack word it never sets (0x20), to
 *     func_80126124_ovl3.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx pointer and the part a pointer (an s32 each on the N64). D_800A84F0.unk8 is D_800A84F8
 * (port_decls.h's SaveEntry rows), whose +6 and +7 the N64 reads as unk6[0] and unk6[1]. func_80147A20_ovl3 writes
 * three pairs of s16 (12 bytes) from x's address; the N64 keeps y right behind x on the stack (sp+0x18, sp+0x20), so
 * the third pair lands in y's first four bytes, which func_80126124_ovl3 reads. The PC keeps x and y in one array,
 * edges[0] and edges[1], so that the same happens. */
void func_801264E8_ovl3(Gfx **gfx, void *part, s32 current, s32 flags) {
    Edge edges[2];
    Gfx *g;
    s32 isCurrent;

    g = *gfx;
    func_80147A20_ovl3(&D_800A10E4.unk14, D_800A9478.unk112 - 4, &edges[0]);
    isCurrent = current == D_800A9478.unk112 - 2;
    func_80126124_ovl3(&g, part, &edges[1], D_800A84F8[D_800A9478.unk112 - 2].unk6, flags | (isCurrent << 8));
    func_80147A20_ovl3(&D_800A10E4.unk14, D_800A9478.unk112 - 3, &edges[0]);
    isCurrent = current == D_800A9478.unk112 - 2;
    func_80126124_ovl3(&g, part, &edges[1], D_800A84F8[D_800A9478.unk112 - 2].unk7, flags | (isCurrent << 8));
    *gfx = g;
}
#else
void func_801264E8_ovl3(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Edge x;
    Edge y;
    s32 g;
    s32 ok;

    g = *arg0;
    func_80147A20_ovl3(&D_800A10E4.unk14, D_800A9478.unk112 - 4, &x);
    ok = arg2 == D_800A9478.unk112 - 2;
    func_80126124_ovl3(&g, arg1, &y, D_800A84F0.unk8[D_800A9478.unk112 - 2].unk6[0], arg3 | (ok << 8));
    func_80147A20_ovl3(&D_800A10E4.unk14, D_800A9478.unk112 - 3, &x);
    ok = arg2 == D_800A9478.unk112 - 2;
    func_80126124_ovl3(&g, arg1, &y, D_800A84F0.unk8[D_800A9478.unk112 - 2].unk6[1], arg3 | (ok << 8));
    *arg0 = g;
}
#endif
