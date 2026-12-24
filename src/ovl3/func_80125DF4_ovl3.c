#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x62];
    u16 unk62;
} Part;
#endif

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    u8 pad114[4];
    s16 unk118;
} Game;

extern Game D_800A9478;
extern Vtx *D_80158328;

u32 func_80034AE0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 and func_8011BF68_ovl3 */
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_8011BF68_ovl3(Vtx *, s32, s32, s32, s32);
#endif
void func_8011C128_ovl3(Vtx *, s32, s32, s32, s32, s32, s32);

/* func_80125DF4_ovl3 - name: drawGridHeader(gfx, part)
 *
 * Draws the head row of the round robin grid (inferred): picture 0x65 over the columns shown, and a lit cell over
 * column D_800A9478 + 0x118.
 */
void func_80125DF4_ovl3(Gfx **arg0, Part *arg1) {
    Gfx *g;
    s32 first;
    s32 last;

    g = *arg0;
    if (D_800A9478.unk112 < 8) {
        first = 0;
        last = D_800A9478.unk112;
    } else if (arg1->unk62 & 0x8000) {
        first = (arg1->unk62 & 0x7F) - 1;
        last = (arg1->unk62 & 0x7F) + 9;
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xED300000, 0x5D43C0);
    } else {
        first = arg1->unk62;
        last = first + 8;
    }
    if (D_800A9478.unk118 >= 0 && D_800A9478.unk118 < D_800A9478.unk112) {
#ifdef TARGET_PC
        /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical address
         * that func_80034AE0 (osVirtualToPhysical) gives. */
        port_dl_write_addr(g++, 0x01004010, D_80158328); /* VTX: 4 vertices, slots 4 to 7 */
#else
        GW(g++, 0x01004010, func_80034AE0(D_80158328));
#endif
        func_8011C128_ovl3(D_80158328++, D_800A9478.unk118 * 14, -14, (D_800A9478.unk118 + 1) * 14, 0, 0xFF, 0xFF);
        D_80158328 += 3;
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        GW(g++, 0x07080A0E, 0x00080E0C);
    }
#ifdef TARGET_PC
    /* PC: the vertices' address, as above. */
    port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
    GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
    func_8011BF68_ovl3(D_80158328++, first * 14, 0, 0, first * 16);
    func_8011BF68_ovl3(D_80158328++, first * 14, -14, 0xF, first * 16);
    func_8011BF68_ovl3(D_80158328++, last * 14, 0, 0, last * 16 - 1);
    func_8011BF68_ovl3(D_80158328++, last * 14, -14, 0xF, last * 16 - 1);
    func_800E06D8_ovl1(&g, 0x65);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0x07000206, 0x604);
    if (arg1->unk62 & 0x8000) {
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xED000000, 0x7803C0);
    }
    *arg0 = g;
}
