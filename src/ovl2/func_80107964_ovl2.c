#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: func_800E20C4_ovl1 with the type of its definition: it builds a matrix at the address it is given. */
void func_800E20C4_ovl1(void *matrix);
#else
void func_800E20C4_ovl1(u8 *);
#endif
void func_80117830_ovl2(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares the display lists D_800F3840, D_800F36C8 and D_800F37D0 */
extern u8 D_800F3840[];
#endif
#ifdef TARGET_PC
/* PC: these four names are fields of overlay 2's scene nodes (port_decls.h, port.h's SceneNode): the display list
 * (+0x10) and the first matrix (+0x1C) of D_801338E0 and of D_801339C0. */
#define D_801338F0 (D_801338E0.dl)
#define D_801338FC (D_801338E0.local)
#define D_801339D0 (D_801339C0.dl)
#define D_801339DC (D_801339C0.local)
#else
extern Gfx *D_801338F0;
extern u8 D_801338FC[];
extern Gfx *D_801339D0;
extern u8 D_801339DC[];
#endif
#ifndef TARGET_PC /* on PC, see above */
extern u8 D_F36C8[];
extern u8 D_F37D0[];
#endif

/* func_80107964_ovl2 - name: buildNodeLists(gfx)
 *
 * Writes the short display lists of overlay 2's scene nodes D_801339C0 and D_801338E0 for this frame (their +0x10,
 * named D_801339D0 and D_801338F0) and sets their first matrices (+0x1C) with func_800E20C4_ovl1; then lets
 * func_80117830_ovl2 add its own commands.
 */
#ifdef TARGET_PC
/* PC: each list's address goes into its command whole (port.h), by the list's own name (D_800F37D0 for D_F37D0, the
 * physical address that the N64 writes). */
void func_80107964_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;

    D_801339D0 = g;
    func_800E20C4_ovl1(D_801339DC);
    port_dl_write_addr(g++, 0xDE000000, D_800F37D0); /* DL: call the list D_800F37D0 */
    GW(g++, 0xE3001201, 0x2000);
    port_dl_write_addr(g++, 0xDE000000, D_800F3840); /* DL: call the list D_800F3840 */
    GW(g++, 0xDF000000, 0);
    D_801338F0 = g;
    func_800E20C4_ovl1(D_801338FC);
    port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call the list D_800F36C8 */
    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    GW(g++, 0xE3001201, 0x2000);
    port_dl_write_addr(g++, 0xDE000000, D_800F3840); /* DL: call the list D_800F3840 */
    GW(g++, 0xDF000000, 0);
    func_80117830_ovl2(&g);
    *arg0 = g;
}
#else
void func_80107964_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;

    D_801339D0 = g;
    func_800E20C4_ovl1(D_801339DC);
    GW(g++, 0xDE000000, D_F37D0);
    GW(g++, 0xE3001201, 0x2000);
    GW(g++, 0xDE000000, D_800F3840);
    GW(g++, 0xDF000000, 0);
    D_801338F0 = g;
    func_800E20C4_ovl1(D_801338FC);
    GW(g++, 0xDE000000, D_F36C8);
    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    GW(g++, 0xE3001201, 0x2000);
    GW(g++, 0xDE000000, D_800F3840);
    GW(g++, 0xDF000000, 0);
    func_80117830_ovl2(&g);
    *arg0 = g;
}
#endif
