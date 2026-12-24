#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8014FC48 for a variable of its own; overlay 3's is D_8014FC48_ovl3. */
#define D_8014FC48 D_8014FC48_ovl3
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x54];
    u16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
} Obj;
#endif

extern s32 D_8014FC48[];
void func_8000A3B8(Gfx **);
void func_8011649C_ovl3(Gfx **, s32, s32, s32);

/* func_8011FA20_ovl3 - name: drawPartPanel(gfx, part)
 *
 * Draws a panel with func_8011649C_ovl3 (+0x57, +0x56), its brightness 0xFF, or dimmed by 24 times the step of
 * D_8014FC48 at the part's frame (+0x54 & 0xF) when +0x60's low four bits are 0.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8011FA20_ovl3(Gfx **arg0, Obj *arg1) {
    Gfx *g;
    s32 c;

    g = *arg0;
    if (arg1->unk60 & 0xF) {
        c = 0xFF;
    } else {
        c = 0xFF - D_8014FC48[arg1->unk54 & 0xF] * 24;
    }
    func_8000A3B8(&g);
    func_8011649C_ovl3(&g, arg1->unk57, arg1->unk56, c);
    GW(g++, 0xE3000C00, 0x80000);
    *arg0 = g;
}
