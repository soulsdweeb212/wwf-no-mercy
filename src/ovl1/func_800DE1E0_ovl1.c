#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DACD8_ovl1 */
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 D_800F2958;
#ifdef TARGET_PC
/* PC: D_800F295F is the last byte of the s32 D_800F295C (port_decls.h) on the big-endian N64, its low 8 bits; the PC
 * takes them from the number (pc_rules.md 3.10). */
#define D_800F295F (D_800F295C & 0xFF)
#else
extern u8 D_800F295F;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F3840, D_8010651C and D_800F36C8 */
extern u8 D_800F3840[];
extern void *D_8010651C;
extern u8 D_F36C8[];
#endif

/* func_800DE1E0_ovl1 - name: drawLastFrame(gfx, grey)
 *
 * Draws the last frame's image (D_8010651C, which frontEndDraw keeps) over the whole screen as a 16-bit texture: at
 * its own size when D_800F2958 is 0 (func_800DACD8_ovl1), else shrunk by D_800F2958 pixels on every side
 * (func_800DB9E8_ovl1). With grey set its colour is the grey D_800F295F, else the byte D_800F295F is its alpha. Then
 * restores overlay 1's settings (D_800F3840) and ends the display list (0xDF).
 *
 * Worth knowing:
 *   - Called by func_801075DC_ovl2 and overlay 3. "Last frame" is inferred from func_800DA568_ovl1.
 */
void func_800DE1E0_ovl1(Gfx **arg0, s32 arg1) {
    Gfx *g = *arg0;

#ifdef TARGET_PC
    /* PC: the list's address goes into the command whole. */
    port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call the list D_800F36C8 */
#else
    GW(g++, 0xDE000000, D_F36C8);
#endif
    GW(g++, 0xE3001201, 0);
    GW(g++, 0xE3001001, 0);
    GW(g++, 0xFC119623, 0xFF2FFFFF);
    if (arg1 != 0) {
        GW(g++, 0xE200001C, 0x442048);
        GW(g++, 0xFA000000, (D_800F295F << 24) | (D_800F295F << 16) | (D_800F295F << 8) | 0xFF);
    } else {
        GW(g++, 0xE200001C, 0x4041C8);
        GW(g++, 0xFA000000, D_800F295F | 0xFFFFFF00);
    }
    if (D_800F2958 == 0) {
        GW(g++, 0xE3000C00, 0);
        func_800DACD8_ovl1(&g, D_8010651C, 2, 0, 0, 0x1E0, 0xF0, 0x1E0, 0xF0);
    } else {
        GW(g++, 0xE3000C00, 0x80000);
        func_800DB9E8_ovl1(&g, D_8010651C, 2, D_800F2958, D_800F2958, 0x1E0, 0xF0, 0x1E0 - D_800F2958 * 2, 0xF0 - D_800F2958 * 2, 0x1E0);
    }
    GW(g++, 0xE3001201, 0x2000);
#ifdef TARGET_PC
    /* PC: as above. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3840); /* DL: call the list D_800F3840 */
#else
    GW(g++, 0xDE000000, D_800F3840);
#endif
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
}
