#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
} Part;
#endif

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Ring;

#ifdef TARGET_PC
/* PC: Info is a row of D_800A84F8, port_decls.h's SaveEntry. */
typedef SaveEntry Info;
#else
typedef struct {
    u8 pad0[2];
    s8 unk2;
    u8 pad3[3];
    s8 unk6;
    s8 unk7;
} Info;
#endif

typedef struct {
    u8 pad0[8];
    Info unk8[1];
} Infos;

extern Ring D_800A10E4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A84F8, the rows that the N64 reaches as D_800A84F0.unk8 */
extern Infos D_800A84F0;
#endif
extern u16 D_80147F60[];
extern Vtx *D_80158328;

u32 func_80034AE0(Vtx *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 */
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011BEE4_ovl3(Vtx *, s32, s32, s32, s32, s32, s32);
void func_8011BF8C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8011C1FC_ovl3(Vtx *, s32, s32, s32, s32, s32, s32);
void func_8011C948_ovl3(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_80126904_ovl3 - name: drawBracketPairs(gfx, part)
 *
 * Draws the lines that join the two entrants of each of the ten matches of D_800A84F0 + 8 (inferred: +6 and +7 their
 * rows, 21 pixels apart), and the current match D_800A10E4 + 0x30 in a brighter colour; while + 0x24 is 3 its line
 * closes in as + 0x28 grows, and a picture of resource 0x3E or D_80147F60[13] marks it.
 */
void func_80126904_ovl3(Gfx **arg0, Part *arg1) {
    Gfx *g;
    Info *p;
    s32 i;
    s32 y0;
    s32 y1;
    s32 w;
    s32 h;
    s32 mid;
    s32 y;
    s32 a;
    s32 b;

    g = *arg0;
    if (D_800A10E4.unk30 < 0) {
        return;
    }
    GW(g++, 0xFC51C6A3, 0x448E7F3F);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    GW(g++, 0xFB000000, -1);
#ifdef TARGET_PC
    /* PC: D_800A84F0.unk8 is D_800A84F8, a variable of its own (port_decls.h). */
    p = D_800A84F8;
#else
    p = D_800A84F0.unk8;
#endif
    for (i = 0; i < 10; i++, p++) {
        if (i == D_800A10E4.unk30 || p->unk6 < 0 || p->unk7 < 0) {
            continue;
        }
        y0 = (p->unk6 - 0.5) * 21.0;
        y1 = (p->unk7 - 5 - 0.5) * 21.0;
#ifdef TARGET_PC
        /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical address
         * that func_80034AE0 (osVirtualToPhysical) gives. */
        port_dl_write_addr(g++, 0x0100600C, D_80158328); /* VTX: 6 vertices, slots 0 to 5 */
#else
        GW(g++, 0x0100600C, func_80034AE0(D_80158328));
#endif
        func_8011C1FC_ovl3(D_80158328++, -0x1A, y0 - 3, 0x1A, y1 - 3, 0x40, 0x40);
        D_80158328++;
        func_8011C1FC_ovl3(D_80158328++, -0x1A, y0, 0x1A, y1, 0xC0, 0xFF);
        D_80158328++;
        func_8011C1FC_ovl3(D_80158328++, -0x1A, y0 + 3, 0x1A, y1 + 3, 0x40, 0x40);
        D_80158328++;
        GW(g++, 0x07000206, 0x604);
        GW(g++, 0x0704060A, 0x00040A08);
    }
#ifdef TARGET_PC
    /* PC: D_800A84F8, as above. */
    p = &D_800A84F8[D_800A10E4.unk30];
#else
    p = &D_800A84F0.unk8[D_800A10E4.unk30];
#endif
    if (p->unk6 >= 0 && p->unk7 >= 0) {
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        y0 = (p->unk6 - 0.5) * 21.0;
        y1 = (p->unk7 - 5 - 0.5) * 21.0;
        if (D_800A10E4.unk24 == 3) {
            w = 0x1A - D_800A10E4.unk28 * 0x1A / 256;
            h = D_800A10E4.unk28 * 3 / 256;
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, 0x01008010, D_80158328); /* VTX: 8 vertices, slots 0 to 7 */
#else
            GW(g++, 0x01008010, func_80034AE0(D_80158328));
#endif
            mid = (y0 + y1) / 2;
            y = y0 + (mid - y0) * D_800A10E4.unk28 / 256;
            func_8011BEE4_ovl3(D_80158328++, -0x1A, -w, y0 - h, y - h, y0 + h, y + h);
            D_80158328 += 3;
            GW(g++, 0x07000206, 0x604);
            y = y1 + (mid - y1) * D_800A10E4.unk28 / 256;
            func_8011BEE4_ovl3(D_80158328++, w, 0x1A, y - h, y1 - h, y + h, y1 + h);
            D_80158328 += 3;
            GW(g++, 0x07080A0E, 0x00080E0C);
        } else {
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
            func_8011BEE4_ovl3(D_80158328++, -0x1A, 0x1A, y0 - 3, y1 - 3, y0 + 3, y1 + 3);
            D_80158328 += 3;
            GW(g++, 0x07000206, 0x604);
        }
        if (D_800A10E4.unk24 == 3) {
#ifdef TARGET_PC
            /* PC: D_800A84F8, as above. */
            p = &D_800A84F8[D_800A10E4.unk30 - 1];
#else
            p = &D_800A84F0.unk8[D_800A10E4.unk30 - 1];
#endif
            y0 = (p->unk6 - 0.5) * 21.0;
            y1 = (p->unk7 - 5 - 0.5) * 21.0;
        }
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        if (p->unk2 == 0) {
            if (func_800E06D8_ovl1(&g, D_80147F60[13]) != 0) {
                s32 c = (y0 + y1) / 2;

                func_8011C948_ovl3(&g, -0xC, c - 0xC, 0xC, c + 0xC, 0, 0, 0x1F, 0x1F);
            }
        } else if (func_800E06D8_ovl1(&g, 0x3E) != 0) {
            if (D_800A10E4.unk24 == 2) {
                GW(g++, 0xFA000000, D_800A10E4.unk28 & 0xFF);
            }
            if (p->unk2 == 3) {
                a = 0x30;
                b = 0x30;
            } else if (p->unk2 == 1) {
                a = 0x10;
                b = 0x20;
            } else {
                a = 0x20;
                b = 0x10;
            }
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, 0x01008010, D_80158328); /* VTX: 8 vertices, slots 0 to 7 */
#else
            GW(g++, 0x01008010, func_80034AE0(D_80158328));
#endif
            func_8011BF8C_ovl3(D_80158328++, -0x1A, y0 - 8, -0xA, y0 + 8, 0, a, 0xF, a + 0xF);
            D_80158328 += 3;
            func_8011BF8C_ovl3(D_80158328++, 0xA, y1 - 8, 0x1A, y1 + 8, 0, b, 0xF, b + 0xF);
            D_80158328 += 3;
            GW(g++, 0x07000206, 0x604);
            GW(g++, 0x07080A0E, 0x00080E0C);
        }
    }
    *arg0 = g;
}
