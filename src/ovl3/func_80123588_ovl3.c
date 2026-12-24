#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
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
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: Pos is a point of a part's box, port_decls.h's MenuPoint, which the functions declared there take. */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x, y;
    s16 s, t;
} Pos;
#endif

#ifdef TARGET_PC
/* PC: an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle, whose +0x4 is the box's points. */
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: the entry is port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[8];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u8 pad62[6];
    Sub *unk68;
} Part;
#endif

#ifdef TARGET_PC
/* PC: Tex is the header of a picture, port_decls.h's MenuPicture (unk4 is its width, unk6 its height). */
typedef MenuPicture Tex;
#else
typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
#endif

typedef struct {
    u16 unk0;
    u8 unk2[2];
    u8 unk4[2];
    u8 pad6[0x2E];
} Team;

typedef struct {
    u8 pad0[0x68];
    Team unk68[7];
} Save;

#ifdef TARGET_PC
/* PC: Text is a drawn text's entry, port_decls.h's TextSlot, which func_800DF3BC_ovl1 returns for a text. */
typedef TextSlot Text;
#else
typedef struct Text Text;
#endif

extern Vtx *D_80158328;
extern s16 D_800457A4;
extern Save D_800A3E48;
extern u16 D_801480FC[];
#ifdef TARGET_PC
/* PC: D_80147F82 is entry 0x11 of the picture ids D_80147F60, and D_8014BE6C entry 2 of the table D_8014BE64, the
 * one variable in each place (port_decls.h declares both). */
#define D_80147F82 (&D_80147F60[0x11])
#define D_8014BE6C D_8014BE64[2]
#else
extern u16 D_80147F82[];
extern Pos *D_8014BE64[];
extern Pos *D_8014BE6C;
#endif

u32 func_80034AE0(Vtx *);
void func_8000A3B8(Gfx **);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A830, func_8000AB9C, func_8000AD94, func_8000AE38, func_800DF3BC_ovl1 and
 * func_800E06D8_ovl1, and those of overlay 3: func_801091F0_ovl3, func_8011C5D4_ovl3, func_8011CD58_ovl3,
 * func_8011CE80_ovl3, func_8011D5C8_ovl3 and func_8011D894_ovl3. The wrestler's row is an s32 there, a u16 here: func_8000AE38's result,
 * which the N64 cuts to 16 bits before it passes it on, is a u16's value, so the cut changes nothing. */
void func_800DABC0_ovl1(s32, Range *, Range *);
s32 func_800ECCF4_ovl1(s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
void func_8011CB64_ovl3(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#else
u8 *func_8000A830(u16, u8);
s8 func_8000AB9C(u16, u8);
s32 func_8000AD94(u16, s32);
s32 func_8000AE38(u8);
void func_800DABC0_ovl1(s32, Range *, Range *);
Text *func_800DF3BC_ovl1(u8 *, s32);
Tex *func_800E06D8_ovl1(Gfx **, s32);
s32 func_800ECCF4_ovl1(s32);
s32 func_801091F0_ovl3(void);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
s32 func_8011C5D4_ovl3(Gfx **, Pos *, Tex *, Range *, Range *, s32, s32);
void func_8011CB64_ovl3(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_8011CD58_ovl3(Text *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Text *, Range *, Range *, s32, s32);
void func_8011D5C8_ovl3(Gfx **, s32, s32, Range *, Range *, s32, s32);
s32 func_8011D894_ovl3(Gfx **, Vtx *, s32, s32 *, s32 *, s32, s32, s32);
#endif
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_80122FBC_ovl3(Gfx **, Part *, Pos *);
s32 func_801240AC_ovl3(void);

/* func_80123588_ovl3 - name: drawTagTeamPart(gfx, part, index)
 *
 * Draws one part of the tag team screens (inferred), by the part's code:
 *   0x8518, 0x8519  the team's three frames (picture 0x458D), then for 0x8518 its picture (D_801480FC, or 0x4627 and
 *                   0x4626 for the first team's special cases) and text 0x4629; for 0x8519 a bar of
 *                   func_800ECCF4_ovl1's length and that length * 10 as a number;
 *   0x851A          each wrestler's small picture (func_8000AB9C + 0x45B3) on a glow (picture 0x459A);
 *   0x851B          each wrestler's name (func_8000A830);
 *   others          the picture of row index of D_80147F82.
 * The team is func_801240AC_ovl3's index into the seven pairs of D_800A3E48 + 0x68.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80123588_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Range x;
    Range y;
    Gfx *g;
    s32 w;
    s32 h;
    Pos *pos;
    Pos *p;
    Tex *tex;
    Text *text;
    Team *team;
    u8 *name;
    s32 n;
    s32 i;
    s32 cnt;
    s32 a;
    s32 b;
    s32 id;
    s32 icon;
    s32 dark;

    g = *arg0;
    if (arg1->unk57 != 0) {
        dark = 0;
        if (arg1->unk4A & 8) {
            func_8011BD60_ovl3(g++, 0x80, arg1->unk56 / 2);
        } else {
            GW(g++, 0xFA000000, arg1->unk56);
        }
    } else {
        dark = 1;
        if (D_800457A4 != 1) {
            func_80122FBC_ovl3(&g, arg1, D_8014BE6C);
        }
        GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
    }
    switch (arg1->unk60) {
    case 0x8518:
    case 0x8519:
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        pos = arg1->unk68->unk4;
        n = func_801240AC_ovl3();
        if (n >= 0 && n < 7) {
            for (i = 0; i < 3; i++) {
                p = &pos[i * 2];
                x.min = p[0].x;
                y.min = p[0].y;
                x.max = p[1].x;
                y.max = p[1].y;
#ifdef TARGET_PC
                /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical
                 * address that func_80034AE0 (osVirtualToPhysical) gives. */
                port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
                GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
                if (func_800E06D8_ovl1(&g, 0x458D) != NULL) {
                    func_8011C004_ovl3(D_80158328++, &x, &y, p[0].s, p[0].t, p[1].s, p[1].t);
                    D_80158328 += 3;
                    GW(g++, 0x07000206, 0x604);
                }
            }
            GW(g++, 0xE7000000, 0);
        }
        if (arg1->unk60 == 0x8518) {
            func_800DABC0_ovl1(arg1->unk54, &x, &y);
            if (n >= 0 && n < 7) {
                id = D_801480FC[n];
                if (func_801091F0_ovl3() != 8 && n == 0) {
                    u16 k = func_8000AE38(D_800A3E48.unk68[0].unk2[0]);

                    if (k == 2) {
                        id = 0x4627;
                    } else if (func_8000AD94(k, 0x29) != 0) {
                        id = 0x4626;
                    }
                }
                if (func_8011C5D4_ovl3(&g, &pos[6], func_800E06D8_ovl1(&g, id), &x, &y, 1, 0) != 0) {
                    GW(g++, 0x07000206, 0x604);
                }
                x.min = pos[10].x;
                y.min = pos[10].y;
                x.max = pos[11].x;
                y.max = pos[11].y;
#ifdef TARGET_PC
                /* PC: the key is the resource id itself (port_decls.h, MenuKey), which the N64 passes as an address. */
                func_800DF3BC_ovl1(0x4629, 0);
#else
                func_800DF3BC_ovl1((u8 *)0x4629, 0);
#endif
                func_80122D88_ovl3(&g, 0x4629, &x, &y);
            }
        } else if (n >= 0 && n < 7) {
            s32 len;

            func_8011CB64_ovl3(&g, pos[8].x, pos[8].y, pos[9].x, pos[9].y, 0, 0, 0xFF, arg1->unk56 / 2, 1);
            len = func_800ECCF4_ovl1(n);
            if (len != 0) {
                func_8011CB64_ovl3(&g, pos[8].x, pos[8].y, pos[8].x + len, pos[9].y, 0xFF, 0, 0, arg1->unk56 / 2, 1);
            }
            GW(g++, 0xFA000000, arg1->unk56);
            x.min = pos[10].x;
            y.min = pos[10].y;
            x.max = pos[11].x;
            y.max = pos[11].y;
#ifdef TARGET_PC
            /* PC: the resource id as the key, as above. */
            func_800DF3BC_ovl1(0x462A, 0);
#else
            func_800DF3BC_ovl1((u8 *)0x462A, 0);
#endif
            func_80122D88_ovl3(&g, 0x462A, &x, &y);
            x.min = pos[12].x;
            y.min = pos[12].y;
            x.max = pos[13].x;
            y.max = pos[13].y;
            func_8011D5C8_ovl3(&g, len * 10, 0xB0, &x, &y, 0x8000, 0x30);
        }
        break;
    case 0x851A:
        GW(g++, 0xFA000000, arg1->unk56);
        cnt = 1;
        n = func_801240AC_ovl3();
        if (n == 1) {
            cnt = 2;
        }
        if (n >= 0 && n < 7) {
            team = &D_800A3E48.unk68[n];
            for (i = 0; i < cnt; i++) {
                if (i == 0) {
                    icon = func_8000AB9C(func_8000AE38(team->unk2[0]), team->unk4[0]) + 0x45B3;
                } else {
                    icon = func_8000AB9C(func_8000AE38(team->unk2[1]), team->unk4[1]) + 0x45B3;
                }
                if (cnt == 1) {
                    a = 0;
                    b = 1;
                } else if (i == 0) {
                    a = 2;
                    b = 3;
                } else {
                    a = 4;
                    b = 5;
                }
                x.min = arg1->unk68->unk4[a].x;
                y.min = arg1->unk68->unk4[a].y;
                x.max = arg1->unk68->unk4[b].x;
                y.max = arg1->unk68->unk4[b].y;
                x.min -= 6;
                x.max += 6;
                y.min -= 6;
                y.max += 6;
                if (func_8011D894_ovl3(&g, D_80158328, 0x459A, &w, &h, 3, arg1->unk56 / 2, 2) != 0) {
#ifdef TARGET_PC
                    /* PC: the vertices' address, as above. */
                    port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
                    GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
                    func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, w, h);
                    D_80158328 += 3;
                    GW(g++, 0x07000206, 0x604);
                    GW(g++, 0xE3001001, 0x8000);
                }
                x.min = arg1->unk68->unk4[a].x;
                y.min = arg1->unk68->unk4[a].y;
                x.max = arg1->unk68->unk4[b].x;
                y.max = arg1->unk68->unk4[b].y;
#ifdef TARGET_PC
                /* PC: the vertices' address, as above. */
                port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
                GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
                GW(g++, 0xFA000000, arg1->unk56);
                tex = func_800E06D8_ovl1(&g, icon & 0xFFFF);
                if (tex != NULL) {
#ifdef TARGET_PC
                    /* PC: MenuPicture names the width and the height. */
                    func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, tex->width, tex->height);
#else
                    func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, tex->unk4, tex->unk6);
#endif
                    D_80158328 += 3;
                    GW(g++, 0x07000206, 0x604);
                }
            }
        }
        break;
    case 0x851B:
        GW(g++, 0xFA000000, arg1->unk56);
        cnt = 1;
        n = func_801240AC_ovl3();
        if (n == 1) {
            cnt = 2;
        }
        if (n >= 0 && n < 7) {
            team = &D_800A3E48.unk68[n];
            for (i = 0; i < cnt; i++) {
                if (i == 0) {
                    name = func_8000A830(func_8000AE38(team->unk2[0]), team->unk4[0]);
                } else {
                    name = func_8000A830(func_8000AE38(team->unk2[1]), team->unk4[1]);
                }
                if (name != NULL) {
#ifdef TARGET_PC
                    /* PC: the name's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
                    text = func_800DF3BC_ovl1(menu_key_text(name), 0x30);
#else
                    text = func_800DF3BC_ovl1(name, 0x30);
#endif
                    if (text != NULL) {
                        func_8000A3B8(&g);
                        if (cnt == 1) {
                            a = 0;
                            b = 1;
                        } else if (i == 0) {
                            a = 2;
                            b = 3;
                        } else {
                            a = 4;
                            b = 5;
                        }
                        x.min = arg1->unk68->unk4[a].x;
                        y.min = arg1->unk68->unk4[a].y;
                        x.max = arg1->unk68->unk4[b].x;
                        y.max = arg1->unk68->unk4[b].y;
                        w = arg1->unk68->unk4[b].s;
                        h = arg1->unk68->unk4[b].t;
                        func_8011CE80_ovl3(&g, text, &x, &y, 0, func_8011CD58_ovl3(text, &x, w));
                    }
                }
            }
        }
        break;
    default:
        if (arg1->unk60 == 0x8530) {
            GW(g++, 0xFA000000, arg1->unk56);
        }
        func_800DABC0_ovl1(arg1->unk54, &x, &y);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        n = D_80147F82[arg2 * 2];
        if (n != 0) {
            func_8011C5D4_ovl3(&g, D_8014BE64[n], func_800E06D8_ovl1(&g, D_80147F82[arg2 * 2 - 1]), &x, &y, 1, dark);
        } else {
            func_8011C5D4_ovl3(&g, arg1->unk68->unk4, func_800E06D8_ovl1(&g, D_80147F82[arg2 * 2 - 1]), &x, &y, 1, dark);
        }
        GW(g++, 0x07000206, 0x604);
        break;
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
