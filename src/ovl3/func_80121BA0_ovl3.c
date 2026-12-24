#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the box's points are MenuPoints;
 * an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's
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
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: as above. */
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

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: a text's entry is port_decls.h's TextSlot (Tex on the N64, whose s16 at +0x10 is the width). */
typedef TextSlot Tex;
#else
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;
#endif

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[9];
    u16 unk60;
    u8 pad62[6];
    Sub *unk68;
} Part;
#endif

typedef struct {
    s32 col;
    s32 row;
    s32 id;
    s32 pos;
} Cur;

extern Vtx *D_80158328;
extern Cur D_801582A0;
extern u8 D_801581C2;
extern u8 D_8014E20C[];
#ifdef TARGET_PC
/* PC: the text entry's two texts of 0x22 bytes are one object, D_80105538 (as func_8013DEE4_ovl3 declares it);
 * D_8010555A is the second. */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
/* port_decls.h declares the list D_8014E538; the vertices' address goes into the command whole (port_dl_write_addr). */
#else
extern u8 D_80105538[];
extern u8 D_8010555A[];
extern u8 D_14E538[];

u32 func_80034AE0(Vtx *);
#endif
void func_8000A3B8(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 and func_800DF3BC_ovl1 */
u8 *func_800DD740_ovl1(s32);
Tex *func_800DF3BC_ovl1(u8 *, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011BDC4_ovl3(Vtx *, s32, s32, s32, s32);
void func_8011BE64_ovl3(Vtx *, s32, s32, s32, s32);
void func_8011C128_ovl3(Vtx *, s32, s32, s32, s32, s32, s32);
void func_8011C39C_ovl3(Vtx *, s32, s32, s32, s32, s32);
void func_8011C3D8_ovl3(Vtx *, s32 *, s32 *, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CE80_ovl3, func_8011D5C8_ovl3, func_8013DDB8_ovl3 and
                   * func_8013DDD4_ovl3 (each a u8, as their definitions return) */
void func_8011CE80_ovl3(Gfx **, Tex *, s32 *, s32 *, s32, s32);
void func_8011D5C8_ovl3(Gfx **, u8 *, s32, s32 *, s32 *, s32, s32);
s32 func_8013DDB8_ovl3(s32);
s32 func_8013DDD4_ovl3(s32);
#endif

/* func_80121BA0_ovl3 - name: drawSettingBar(gfx, part)
 *
 * Draws a setting with a bar of marks (inferred): its title (a character text by +0x60's id), a bar as wide as the
 * setting's count (func_8013DDB8_ovl3, at most 16), the marks in it (or one whole text for bit 0x80), the chosen mark
 * framed when D_801582A0's column is below 15 and D_801581C2 has bit 0x40 or 0x80 (its width by func_8013DDD4_ovl3's
 * flags), and the text D_80105538 or D_8010555A over the bar.
 */
void func_80121BA0_ovl3(Gfx **arg0, Part *arg1) {
    s32 x[4];
    s32 y[4];
    Gfx *g;
    Pos *pos;
    Tex *tex;
    u8 *title;
    u8 *text;
    s32 id;
    s32 count;
    s32 w;
    s32 tw;
    s32 hit;
    s32 a;
    s32 b;
    s32 i;
    s32 flags;

    g = *arg0;
    id = (arg1->unk60 & 0x7F) | 0x5100;
    if (arg1->unk60 & 0x80) {
        title = func_800DD740_ovl1(0xF16F);
#ifdef TARGET_PC
        /* PC: the first of the two texts of D_80105538, as above. */
        text = D_80105538[0];
#else
        text = D_80105538;
#endif
    } else {
        switch (id) {
        case 0x5115:
            title = func_800DD740_ovl1(0xF19A);
            break;
        case 0x5116:
            title = func_800DD740_ovl1(0xF19B);
            break;
        case 0x5117:
            title = func_800DD740_ovl1(0xF19C);
            break;
        case 0x510D:
            title = func_800DD740_ovl1(0xF18E);
            break;
        case 0x510F:
            title = func_800DD740_ovl1(0xF190);
            break;
        case 0x5111:
            title = func_800DD740_ovl1(0xF192);
            break;
        case 0x5113:
            title = func_800DD740_ovl1(0xF194);
            break;
        case 0x5112:
            title = func_800DD740_ovl1(0xF193);
            break;
        case 0x5114:
            title = func_800DD740_ovl1(0xF195);
            break;
        default:
            title = func_800DD740_ovl1(0xF170);
            break;
        }
        text = D_8010555A;
    }
    count = func_8013DDB8_ovl3(id);
#ifdef TARGET_PC
    /* PC: the vertices' address through port.h's port_dl_write_addr; the N64 writes the physical address (func_80034AE0). */
    port_dl_write_addr(g++, 0x0100600C, D_80158328); /* VTX: 6 vertices at D_80158328 into slots 0 to 5 */
#else
    GW(g++, 0x0100600C, func_80034AE0(D_80158328));
#endif
    pos = arg1->unk68->unk4;
    x[0] = pos[0].x;
    y[0] = pos[0].y;
    x[1] = pos[1].x;
    y[1] = pos[1].y;
    func_8011C3D8_ovl3(D_80158328++, x, y, 0, 0, 0x7F, 0x1F);
    D_80158328 += 3;
    x[0] = pos[2].x;
    y[0] = pos[2].y;
    x[1] = pos[3].x;
    y[1] = pos[3].y;
    w = count * 14 + 4;
    if (count < 16) {
        tw = (x[1] - x[0]) * count / 16;
    } else {
        tw = x[1] - x[0];
    }
    x[1] = x[0] + tw;
    func_8011C39C_ovl3(D_80158328++, x[0] + tw, -7, 0x7F, 0, 0xFF);
    func_8011C39C_ovl3(D_80158328++, x[0] + tw, 7, 0x7F, 0xF, 0);
    GW(g++, 0xE7000000, 0);
    func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0x40 / 256);
    GW(g++, 0xFC51FEA3, 0x44FE773B);
    GW(g++, 0x07000206, 0x604);
    tex = NULL;
    hit = 0;
    if (text != NULL) {
#ifdef TARGET_PC
        /* PC: the text goes to func_800DF3BC_ovl1 as a text's key (port_decls.h, MenuKey). */
        tex = func_800DF3BC_ovl1(menu_key_text(text), 0x80000034);
#else
        tex = func_800DF3BC_ovl1(text, 0x80000034);
#endif
        if (tex == NULL) {
            return;
        }
        if (arg1->unk60 & 0x80) {
            GW(g++, 0x0702080A, 0x20A06);
        } else {
            for (i = 0; i < count; i++) {
                s32 k;
                s32 x0;
                s32 x1;

#ifdef TARGET_PC
                /* PC: as above. */
                port_dl_write_addr(g++, 0x01004018, D_80158328); /* VTX: 4 vertices at D_80158328 into slots 8 to 11 */
#else
                GW(g++, 0x01004018, func_80034AE0(D_80158328));
#endif
                k = tw * 14;
                x0 = i * k;
                x0 /= w;
                x1 = (i + 1) * k;
                x1 /= w;
                func_8011C128_ovl3(D_80158328++, x[0] + x0 + 1, -6, x[0] + x1 + 1, 8, 0, 0xFF);
                D_80158328 += 3;
                GW(g++, 0x07101216, 0x101614);
            }
            if (D_801582A0.col < 15 && (D_801581C2 & 0xC0)) {
                s32 k;

                flags = func_8013DDD4_ovl3(id);
                if (flags & 1) {
                    a = D_8014E20C[D_801582A0.pos * 2];
                    b = D_8014E20C[D_801582A0.pos * 2 + 1];
                } else if (flags & 2) {
                    a = D_801582A0.pos * 3;
                    b = a + 2;
                } else {
                    a = D_801582A0.pos;
                    b = a + 1;
                }
                hit = 1;
                k = tw * 14;
                a = x[0] + a * k / w + 1;
                b = x[0] + b * k / w + 1;
                func_8011BD60_ovl3(g++, 0, arg1->unk56 / 2);
#ifdef TARGET_PC
                /* PC: as above. */
                port_dl_write_addr(g++, 0x01004028, D_80158328); /* VTX: 4 vertices at D_80158328 into slots 16 to 19 */
#else
                GW(g++, 0x01004028, func_80034AE0(D_80158328));
#endif
                func_8011BE64_ovl3(D_80158328++, a, -6, b, 8);
                D_80158328 += 3;
                GW(g++, 0x07202226, 0x202624);
            }
        }
#ifdef TARGET_PC
        /* PC: TextSlot's width, a u16, read as s16 as the N64 does. */
        if (w < (s16)tex->width) {
            w = (s16)tex->width;
        }
#else
        if (w < tex->unk10) {
            w = tex->unk10;
        }
#endif
    }
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    func_8000A3B8(&g);
#ifdef TARGET_PC
    /* PC: x[0] and x[1] (y[0] and y[1]) are the min and max of a MenuRange, the type that port_decls.h gives
     * func_8011CE80_ovl3 and func_8011D5C8_ovl3 (two s32s, the same bytes); the title goes as a text's key (MenuKey). */
    if (text != NULL) {
        func_8011CE80_ovl3(&g, tex, (MenuRange *)x, (MenuRange *)y, 4, w);
    }
    x[0] = pos[0].x;
    y[0] = pos[0].y;
    x[1] = pos[1].x;
    y[1] = pos[1].y;
    func_8011D5C8_ovl3(&g, menu_key_text(title), 0x30, (MenuRange *)x, (MenuRange *)y, 4, 0x30);
#else
    if (text != NULL) {
        func_8011CE80_ovl3(&g, tex, x, y, 4, w);
    }
    x[0] = pos[0].x;
    y[0] = pos[0].y;
    x[1] = pos[1].x;
    y[1] = pos[1].y;
    func_8011D5C8_ovl3(&g, title, 0x30, x, y, 4, 0x30);
#endif
    if (hit != 0) {
#ifdef TARGET_PC
        /* PC: the vertices' address through port_dl_write_addr, as above. */
        port_dl_write_addr(g++, 0x01008040, D_80158328); /* VTX: 8 vertices at D_80158328 into slots 24 to 31 */
#else
        GW(g++, 0x01008040, func_80034AE0(D_80158328));
#endif
        func_8011BDC4_ovl3(D_80158328++, a - 1, -7, b + 1, 9);
        D_80158328 += 3;
        func_8011BDC4_ovl3(D_80158328++, a, -6, b, 8);
        D_80158328 += 3;
#ifdef TARGET_PC
        /* PC: the list's address through port.h's port_dl_write_addr; the N64 writes its physical address D_14E538. */
        port_dl_write_addr(g++, 0xDE000000, D_8014E538); /* DL: call the list D_8014E538 */
#else
        GW(g++, 0xDE000000, D_14E538);
#endif
    }
    *arg0 = g;
}
