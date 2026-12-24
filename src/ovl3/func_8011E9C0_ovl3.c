#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    Range y;
    Range x;
} Box;

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[0xA];
    s16 unk54;
    u8 pad56[0xA];
    u16 unk60;
    u16 unk62;
} Obj;
#endif

#ifdef TARGET_PC
/* PC: D_80147F76 is entry 0xB of the picture ids D_80147F60 (port_decls.h), the one variable there. */
#define D_80147F76 (D_80147F60[0xB])
/* PC: func_8011E804_ovl3's first parameter is a u8, as in its definition (andi a0, 0xFF), so that the call narrows the
 * number as the N64's callee does. port_decls.h declares func_800E06D8_ovl1. */
void func_8011E804_ovl3(u8, Box *);
#else
extern u16 D_80147F76;
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_8011E804_ovl3(s32, Box *);
#endif
void func_8011E83C_ovl3(Gfx **, Box *, s32);

/* func_8011E9C0_ovl3 - name: drawGrowingFrame(gfx, part)
 *
 * For a part of kind 0x8126 (+0x60), draws a frame (func_8011E83C_ovl3 with picture D_80147F76) that grows from the
 * box of row +0x62 of D_8014E224 towards (-132, -12) to (132, 180) as +0x48 runs to 0x7F. Ends the list instead
 * (G_ENDDL) for other parts or when the picture is missing.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8011E9C0_ovl3(Gfx **arg0, Obj *arg1) {
    Box b;
    Gfx *g;
    s32 n;

    g = *arg0;
    if (arg1->unk60 != 0x8109 && func_800E06D8_ovl1(&g, D_80147F76) != 0 && arg1->unk60 == 0x8126) {
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        GW(g++, 0xFA000000, 0xFF);
        GW(g++, 0xE200001C, 0x504240);
        GW(g++, 0xE3001001, 0x8000);
        func_8011E804_ovl3(arg1->unk62, &b);
        n = arg1->unk48;
        if (n <= 0) {
            n += 0x7F;
        }
        b.y.min += (-12.0 - b.y.min) * n * (1.0 / 127);
        b.y.max += (180.0 - b.y.max) * n * (1.0 / 127);
        b.x.min += (-132.0 - b.x.min) * n * (1.0 / 127);
        b.x.max += (132.0 - b.x.max) * n * (1.0 / 127);
        func_8011E83C_ovl3(&g, &b, arg1->unk54);
        *arg0 = g;
    } else {
        GW(g++, 0xDF000000, 0);
        *arg0 = g;
    }
}
