#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of func_8011CE80_ovl3's x and y there. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x54];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
} Obj;
#endif

extern Vtx *D_80158328;

void func_8011BD60_ovl3(Gfx *, s32, s32);
#ifndef TARGET_PC /* on PC, the vertices' address goes into the command whole (port_dl_write_addr) */
u32 func_80034AE0(Vtx *);
#endif
void func_8011C128_ovl3(Vtx *, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD670_ovl1 (it returns a TextSlot *) and func_8011CE80_ovl3 */
s32 func_800DD670_ovl1(Gfx **, s32, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);
#endif

/* func_80120288_ovl3 - name: drawTenLines(gfx, part)
 *
 * Draws ten dark bars 12 pixels apart in the part's box and over them the character texts 0xF150 to 0xF159
 * (func_800DD670_ovl1), 0x50 wide.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80120288_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 i;
#ifdef TARGET_PC
    /* PC: the text's entry, as func_800DD670_ovl1 returns it, is a pointer. */
    TextSlot *tex;
#else
    s32 tex;
#endif

    g = *arg0;
    GW(g++, 0xE7000000, 0);
    func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0x60 / 256);
    GW(g++, 0xFC51FEA3, 0x44FE773B);
    x.min = arg1->unk68->unk4[0].x;
    x.max = arg1->unk68->unk4[2].x;
    for (i = 0; i < 10; i++) {
        y.min = arg1->unk68->unk4[0].y;
        y.min += (i - 5) * 12;
        y.max = arg1->unk68->unk4[2].y;
        y.max += (i - 5) * 12;
#ifdef TARGET_PC
        /* PC: the vertices' address through port.h's port_dl_write_addr; the N64 writes the physical address (func_80034AE0). */
        port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices at D_80158328 into slots 0 to 3 */
#else
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
        func_8011C128_ovl3(D_80158328++, x.min, y.min, x.max, y.max, 0, 0xFF);
        D_80158328 += 3;
        GW(g++, 0x07000206, 0x604);
    }
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    for (i = 0; i < 10; i++) {
        tex = func_800DD670_ovl1(&g, i + 0xF150, 0x30);
        if (tex != 0) {
            x.min = arg1->unk68->unk4[0].x;
            x.max = arg1->unk68->unk4[1].x;
            y.min = arg1->unk68->unk4[0].y + (i - 5) * 12;
            y.max = arg1->unk68->unk4[1].y + (i - 5) * 12;
            func_8011CE80_ovl3(&g, tex, &x, &y, 4, 0x50);
        }
    }
    *arg0 = g;
}
