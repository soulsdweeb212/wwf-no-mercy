#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: the part is a screen's entry, port_decls.h's MenuEntry; the record at its +0x68 (a row of D_8014BA98) is
 * MenuEntryStyle, which holds two addresses: a display list to call after the part, and the part's box (MenuPoint, its
 * corners), which func_80122ABC_ovl3 and func_8011C8C0_ovl3 take as pointers. */
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    Gfx *unk0;
    s32 unk4;
} Sub;

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
    u8 pad56[0xA];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
} Part;
#endif

extern u16 D_80147F60[];
extern u16 D_80148494[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1, func_8011C8C0_ovl3 and func_80122ABC_ovl3 */
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_8011C8C0_ovl3(Gfx **, Part *, s32, s32, s32);
void func_80122ABC_ovl3(Gfx **, Part *, s32, s32, s32, s32);
#endif
void func_8011ED80_ovl3(Gfx **, Part *, s32);
void func_8011F304_ovl3(Gfx **, Part *);
void func_8011F60C_ovl3(Gfx **, Part *, s32);
void func_80124E50_ovl3(Gfx **, Part *);
void func_8011DCC4_ovl3(Gfx **, Part *, s32, s32);
void func_80121080_ovl3(Gfx **, Part *);
void func_801210C4_ovl3(Gfx **, Part *);
void func_801211D4_ovl3(Gfx **, Part *);
void func_8012AAF8_ovl3(Gfx **, Part *);
void func_8011FA20_ovl3(Gfx **, Part *);
void func_8011FADC_ovl3(Gfx **, Part *);
void func_80124698_ovl3(Gfx **, Part *, s32);
void func_8012AFB0_ovl3(Gfx **, Part *);
void func_80124690_ovl3(Gfx **, Part *);
void func_80127DCC_ovl3(Gfx **, Part *);
void func_80128384_ovl3(Gfx **, Part *);
void func_80128A3C_ovl3(Gfx **, Part *, s32);
void func_80128D2C_ovl3(Gfx **, Part *, s32);
void func_80129E08_ovl3(Gfx **, Part *, s32);
void func_8012A648_ovl3(Gfx **, Part *);
void func_80122E08_ovl3(Gfx **, Part *, s32);
void func_8011FD1C_ovl3(Gfx **, Part *);
void func_80120288_ovl3(Gfx **, Part *);
void func_80120530_ovl3(Gfx **, Part *);
void func_80122410_ovl3(Gfx **, Part *);
void func_801212D8_ovl3(Gfx **, Part *);
void func_80121BA0_ovl3(Gfx **, Part *);
void func_80120918_ovl3(Gfx **, Part *);
void func_80120C00_ovl3(Gfx **, Part *);
void func_8011E9C0_ovl3(Gfx **, Part *);
void func_80120D18_ovl3(Gfx **, Part *);
void func_801252B0_ovl3(Gfx **, Part *);
void func_80125864_ovl3(Gfx **, Part *);
void func_80125DF4_ovl3(Gfx **, Part *);
void func_80126624_ovl3(Gfx **, Part *);
void func_80126904_ovl3(Gfx **, Part *);
void func_8012B4F0_ovl3(Gfx **, Part *);
void func_8012CEE0_ovl3(Gfx **, Part *);
void func_8012CD2C_ovl3(Gfx **, Part *);
void func_8012CED4_ovl3(Gfx **, Part *);
void func_8012CEE8_ovl3(Gfx **);
void func_8011E624_ovl3(Gfx **, Part *);
void func_80123588_ovl3(Gfx **, Part *, s32);
void func_8012412C_ovl3(Gfx **, Part *, s32);
void func_801232A4_ovl3(Gfx **, Part *, s32);

/* func_80106B14_ovl3 - name: drawMenuEntry(gfx, entry, x, y)
 *
 * Draws one entry of a screen into the display list at *gfx, by its kind (the high byte of its +0x60): a function of
 * its own for each of some fifty kinds (texts, pictures, numbers, frames), nothing for a few, and for any other kind
 * its box (the row at its +0x68, field +4) with the picture D_80147F60[+0x60] (func_8011C8C0_ovl3). Kinds 0xF0 to
 * 0xF3 draw a character's text in the entry's box (func_80122ABC_ovl3), with the pairs of D_80148494 below code 0xF0CE.
 * Unless the kind drew its own end, it then calls the entry's display list (the row's field +0), if any.
 *
 * Terms:
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - x and y are passed on only to the kind 0x30 (func_8011DCC4_ovl3).
 *   - The low byte of +0x60 goes to many of the kinds' functions as a number of their own.
 */
void func_80106B14_ovl3(Gfx **arg0, Part *part, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    s32 k = part->unk60 & 0xFF;
    s32 done = 0;
#ifdef TARGET_PC /* PC: the picture of the default case, in a named local */
    MenuPicture *picture;
#endif

    switch (part->unk60 & 0xFF00) {
    case 0x5400:
    case 0x6600:
    case 0x6700:
    case 0x7800:
    case 0x7A00:
    case 0x8200:
    case 0x8400:
        break;
    case 0xFF00:
        GW(g++, 0xDF000000, 0);
        break;
    case 0x800:
        func_8011ED80_ovl3(&g, part, part->unk62);
        break;
    case 0x900:
        func_8011F304_ovl3(&g, part);
        break;
    case 0x3200:
        func_8011F60C_ovl3(&g, part, k);
        break;
    case 0x1300:
        func_80124E50_ovl3(&g, part);
        break;
    case 0x3000:
        func_8011DCC4_ovl3(&g, part, arg2, arg3);
        break;
    case 0x3100:
        func_80121080_ovl3(&g, part);
        break;
    case 0x3300:
        func_801210C4_ovl3(&g, part);
        break;
    case 0x3400:
        func_801211D4_ovl3(&g, part);
        break;
    case 0x700:
        func_8012AAF8_ovl3(&g, part);
        break;
    case 0x2100:
        func_8011FA20_ovl3(&g, part);
        break;
    case 0x2400:
        func_8011FADC_ovl3(&g, part);
        break;
    case 0x6500:
        func_80124698_ovl3(&g, part, k);
        done = 1;
        break;
    case 0x6A00:
        func_8012AFB0_ovl3(&g, part);
        break;
    case 0x6200:
        func_80124690_ovl3(&g, part);
        done = 1;
        break;
    case 0x5100:
        func_80127DCC_ovl3(&g, part);
        break;
    case 0x8800:
        func_80128384_ovl3(&g, part);
        break;
    case 0x5500:
        func_80128A3C_ovl3(&g, part, k);
        break;
    case 0x5700:
        func_80128D2C_ovl3(&g, part, k);
        break;
    case 0x5800:
    case 0x5900:
    case 0x5A00:
    case 0x5B00:
        func_80129E08_ovl3(&g, part, k);
        break;
    case 0x5C00:
        func_8012A648_ovl3(&g, part);
        done = 1;
        break;
    case 0xF000:
    case 0xF100:
    case 0xF200:
    case 0xF300:
        if (part->unk60 < 0xF0CE) {
            k = part->unk60 - 0xF000;
            func_80122ABC_ovl3(&g, part, part->unk68->unk4, D_80148494[k * 2], D_80148494[k * 2 + 1], part->unk54);
        } else {
            func_80122ABC_ovl3(&g, part, part->unk68->unk4, part->unk60, 0, part->unk54);
        }
        done = 1;
        break;
    case 0x600:
        func_80122E08_ovl3(&g, part, k);
        GW(g++, 0xDF000000, 0);
        done = 1;
        break;
    case 0x7300:
        func_8011FD1C_ovl3(&g, part);
        break;
    case 0x7400:
        func_80120288_ovl3(&g, part);
        break;
    case 0x7500:
        func_80120530_ovl3(&g, part);
        break;
    case 0x6400:
        func_80122410_ovl3(&g, part);
        break;
    case 0x7C00:
        func_801212D8_ovl3(&g, part);
        break;
    case 0x7D00:
        func_80121BA0_ovl3(&g, part);
        break;
    case 0x7900:
        func_80120918_ovl3(&g, part);
        break;
    case 0x7B00:
        func_80120C00_ovl3(&g, part);
        break;
    case 0x8100:
        func_8011E9C0_ovl3(&g, part);
        break;
    case 0x8300:
        func_80120D18_ovl3(&g, part);
        break;
    case 0x1000:
        func_801252B0_ovl3(&g, part);
        break;
    case 0x1400:
        func_80125864_ovl3(&g, part);
        break;
    case 0x1500:
        func_80125DF4_ovl3(&g, part);
        break;
    case 0x1200:
        func_80126624_ovl3(&g, part);
        break;
    case 0x1100:
        func_80126904_ovl3(&g, part);
        break;
    case 0x6800:
        func_8012B4F0_ovl3(&g, part);
        break;
    case 0x6B00:
        func_8012CEE0_ovl3(&g, part);
        break;
    case 0x6900:
    case 0x6C00:
        func_8012CD2C_ovl3(&g, part);
        break;
    case 0x6D00:
        func_8012CED4_ovl3(&g, part);
        break;
    case 0xB00:
        func_8012CEE8_ovl3(&g);
        done = 1;
        break;
    case 0xC00:
        func_8011E624_ovl3(&g, part);
        break;
    case 0x8500:
        func_80123588_ovl3(&g, part, k);
        GW(g++, 0xDF000000, 0);
        done = 1;
        break;
    case 0x8600:
        func_8012412C_ovl3(&g, part, k);
        break;
    case 0x8700:
        func_801232A4_ovl3(&g, part, k);
        GW(g++, 0xDF000000, 0);
        done = 1;
        break;
    default:
#ifdef TARGET_PC
        /* PC: func_8011C8C0_ovl3 takes the picture as a pointer and four parameters (port_decls.h); it never reads the
         * N64's fifth argument, 0. */
        picture = func_800E06D8_ovl1(&g, D_80147F60[part->unk60]);
        func_8011C8C0_ovl3(&g, part, part->unk68->unk4, picture);
#else
        func_8011C8C0_ovl3(&g, part, part->unk68->unk4, func_800E06D8_ovl1(&g, D_80147F60[part->unk60]), 0);
#endif
        break;
    }
    if (done == 0 && part->unk68->unk0 != NULL) {
#ifdef TARGET_PC
        /* PC: the command holds the list's address whole (port.h). */
        port_dl_write_addr(g++, 0xDE000000, part->unk68->unk0); /* DL: call the part's display list */
#else
        GW(g++, 0xDE000000, (u32)part->unk68->unk0 - 0x80000000);
#endif
    }
    *arg0 = g;
}
