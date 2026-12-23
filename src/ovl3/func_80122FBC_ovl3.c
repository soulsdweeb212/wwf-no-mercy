#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8014FD00 for a variable of its own; overlay 3's is D_8014FD00_ovl3. */
#define D_8014FD00 D_8014FD00_ovl3
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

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
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x54];
    s16 unk54;
} Part;
#endif

extern Vtx *D_80158328;
extern s32 D_8014FCFC;
extern s32 D_8014FD00;

u32 func_80034AE0(Vtx *);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D894_ovl3 */
s32 func_8011D894_ovl3(Gfx **, Vtx *, s32, s32 *, s32 *, s32, s32, s32);
#endif
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);

void func_80122FBC_ovl3(Gfx **arg0, Part *arg1, Pos *arg2) {
    Pos v[2];
    Range x;
    Range y;
    Gfx *g;
    s32 w;
    s32 h;

    g = *arg0;
    if (D_8014FD00 != 0) {
        D_8014FCFC++;
        if (D_8014FCFC > 10) {
            D_8014FD00 = 0;
            D_8014FCFC = 10;
        }
    } else {
        D_8014FCFC--;
        if (D_8014FCFC <= 0) {
            D_8014FD00 = 1;
            D_8014FCFC = 0;
        }
    }
    v[0].x = arg2[0].x - (D_8014FCFC * 1.5 + 3.0);
    v[0].y = arg2[0].y - (D_8014FCFC * 0.5 + 1.0);
    v[1].x = arg2[1].x + (D_8014FCFC * 1.5 + 3.0);
    v[1].y = arg2[1].y + (D_8014FCFC * 0.5 + 1.0);
    v[0].z = 0;
    v[0].flag = 0;
    v[1].z = 0x80;
    v[1].flag = 0x20;
    x.min = v[0].x;
    y.min = v[0].y;
    x.max = v[1].x;
    y.max = v[1].y;
    func_800DAC40_ovl1(arg1->unk54, &x, &y);
    if (func_8011D894_ovl3(&g, D_80158328, 0x4583, &w, &h, 10, 0xFF, -1) != 0) {
#ifdef TARGET_PC
        /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical address
         * that func_80034AE0 (osVirtualToPhysical) gives. */
        port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: four vertices, slots 0 to 3 */
#else
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
        func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, w, h);
        D_80158328 += 3;
        GW(g++, 0x07000206, 0x604);
    }
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xE3001001, 0x8000);
    *arg0 = g;
}
