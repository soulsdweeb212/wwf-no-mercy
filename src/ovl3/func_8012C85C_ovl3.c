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

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;
#endif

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
/* PC: as above. */
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
} Part;
#endif

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
    u8 padF[0x13];
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} Unk800BD4D0;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: the teams at +0xD8 of D_800BD4D0 are D_800BD5A8, a variable of its own (as func_800E430C_ovl1 names it). */
extern Team D_800BD5A8[];
#else
extern Unk800BD4D0 D_800BD4D0;
#endif
extern Vtx *D_80158328;
extern u16 D_801480FC[];
extern u16 D_8014810C[];
extern u16 D_80148124[];

u32 func_80034AE0(void *);
void func_8000A3B8(Gfx **);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD740_ovl1, func_800E06D8_ovl1 and func_8011D5C8_ovl3. */
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
#else
u8 *func_800DD740_ovl1(s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
void func_8011D5C8_ovl3(Gfx **, u8 *, s32, Range *, Range *, s32, s32);
#endif
void func_8012B9E8_ovl3(Gfx **, Pos *, Team *);
void func_8012BBB0_ovl3(Gfx **, Pos *, Team *, s32);

/* func_8012C85C_ovl3 - name: drawCardMatch(gfx, part, match, flags)
 *
 * Draws match number match of the card D_800BD4D0 + 0xD8 (inferred): character 0xF197 when it is empty, else the
 * picture of its kind (D_80148124), its title pictures (D_801480FC, D_8014810C), picture 0x4854, its wrestlers'
 * names (func_8012B9E8_ovl3) and pictures (func_8012BBB0_ovl3).
 */
void func_8012C85C_ovl3(Gfx **arg0, Part *arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;
    Team *team;

    g = *arg0;
    p = arg1->unk68->unk4;
#ifdef TARGET_PC
    /* PC: team arg2 of D_800BD5A8, as above. */
    team = &D_800BD5A8[arg2];
#else
    team = &D_800BD4D0.unkD8[arg2];
#endif
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    func_8000A3B8(&g);
    if (team->unk2[0] == 0) {
        x.min = p[2].x;
        y.min = p[2].y;
        x.max = p[3].x;
        y.max = p[3].y;
#ifdef TARGET_PC
        /* PC: the character's text is an address, which the key holds whole (port_decls.h, MenuKey). */
        func_8011D5C8_ovl3(&g, menu_key_text(func_800DD740_ovl1(0xF197)), 0x8030, &x, &y, 0x8000, 0x100);
#else
        func_8011D5C8_ovl3(&g, func_800DD740_ovl1(0xF197), 0x8030, &x, &y, 0x8000, 0x100);
#endif
    } else {
        x.min = p[4].x;
        y.min = p[4].y;
        x.max = p[5].x;
        y.max = p[5].y;
#ifdef TARGET_PC
        /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical address
         * that func_80034AE0 (osVirtualToPhysical) gives. */
        port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
        if (func_800E06D8_ovl1(&g, D_80148124[team->unkE * 2]) != 0) {
            if (D_80148124[team->unkE * 2 + 1] != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x5F, 0x1F);
                D_80158328 += 3;
            } else {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0x1F);
                D_80158328 += 3;
            }
            GW(g++, 0x07000206, 0x604);
        }
        if (team->unk0 >= 0) {
            x.min = p[10].x;
            y.min = p[10].y;
            x.max = p[11].x;
            y.max = p[11].y;
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
            if (func_800E06D8_ovl1(&g, D_801480FC[team->unk0]) != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0x1F);
                D_80158328 += 3;
                GW(g++, 0x07000206, 0x604);
            }
            x.min = p[6].x;
            y.min = p[6].y;
            x.max = p[7].x;
            y.max = p[7].y;
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
            if (func_800E06D8_ovl1(&g, D_8014810C[team->unk0]) != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0xF);
                D_80158328 += 3;
                GW(g++, 0x07000206, 0x604);
            }
            x.min = p[8].x;
            y.min = p[8].y;
            x.max = p[9].x;
            y.max = p[9].y;
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices, slots 0 to 3 */
#else
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
            if (func_800E06D8_ovl1(&g, 0x4854) != 0) {
                func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, 0x7F, 0xF);
                D_80158328 += 3;
                GW(g++, 0x07000206, 0x604);
            }
        }
        GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
        func_8012B9E8_ovl3(&g, p, team);
        func_8012BBB0_ovl3(&g, p, team, arg1->unk56);
    }
    *arg0 = g;
}
