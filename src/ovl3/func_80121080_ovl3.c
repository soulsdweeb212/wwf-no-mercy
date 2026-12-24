#include "common.h"

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
typedef MenuEntry Obj;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x61];
    u8 unk61;
} Obj;
#endif

#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), which func_80120D98_ovl3 takes by its address, as its definition does. */
void func_80120D98_ovl3(Gfx **, Obj *, s32, s32, s32);
#else
void func_80120D98_ovl3(s32 *, Obj *, s32, s32, s32);
#endif

/* func_80121080_ovl3 - name: drawPartTitle(gfx, part)
 *
 * Draws the title +0x61 with func_80120D98_ovl3 (narrow, not moved).
 *
 * Worth knowing:
 *   - The C keeps the cursor in an s32; func_80120D98_ovl3 writes the cursor back through its address.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64 (func_80120D98_ovl3 writes a whole pointer through &g).
 * The N64 reads the byte +0x61, the low byte of the u16 at +0x60. */
void func_80121080_ovl3(Gfx **arg0, Obj *arg1) {
    Range x; /* unused */
    Range y;
    Gfx *g;
    u8 kind = arg1->unk60 & 0xFF;

    g = *arg0;
    func_80120D98_ovl3(&g, arg1, kind, 0, 0);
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
