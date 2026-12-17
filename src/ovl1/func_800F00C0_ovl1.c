#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80007FF8 and func_8000805C, which take a line's address. func_800EF760_ovl1 returns
 * the text's address, as its PC definition does. */
u8 *func_800EF760_ovl1(s32);
#else
s32 func_80007FF8(s32);
s32 func_8000805C(s32);
#endif
void func_8000A3B8(Gfx **);
void func_800DE14C_ovl1(Gfx **, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1, and func_800EF760_ovl1 is declared above */
Img *func_800DF3BC_ovl1(s32, s32);
s32 func_800EF760_ovl1(u16);
#endif
void func_800EF798_ovl1(Gfx **, s32, s32, s32, s32, s32);
s32 func_800EFB5C_ovl1(Gfx **, Img **, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EFCC4_ovl1 */
void func_800EFCC4_ovl1(Gfx **, s32, s32, s32, s32, s32);
#endif
void func_800EFFD4_ovl1(Gfx **, Img **, s32);
extern u16 D_80106682;
extern s16 D_801066D8;
extern u16 D_801066E0;

/* func_800F00C0_ovl1 - name: drawMessageBox(gfx)
 *
 * Draws overlay 1's message: the text findSheetText(D_801066E0) in up to 10 lines, by D_80106682: as a choice
 * (bit 0x80: drawTextChoice), or in a growing box (drawBoxFrame), typed out over time (typeOutTextLines), with
 * D_801066D8 as its clock (8 to 0x7FF: typing; 0x400: done).
 */
void func_800F00C0_ovl1(Gfx **arg0) {
#ifdef TARGET_PC
    /* PC: the text's address and those of its lines are pointers (s32 on the N64). */
    u8 *str[10];
#else
    s32 str[10];
#endif
    Img *img[10];
    Gfx *g = *arg0;
#ifdef TARGET_PC
    /* PC: as above. */
    u8 *s;
#else
    s32 s;
#endif
    s32 total;
    s32 n;
    s32 max;
    s32 flags;
    s32 x;
    s32 center;
    s32 sel;
    s32 t;
    s32 y;
    s32 i;

    if (!(D_80106682 & 0x80) && D_801066D8 == -1) {
        return;
    }
    s = func_800EF760_ovl1(D_801066E0);
    if (s == 0) {
        return;
    }
    total = func_8000805C(s);
    str[0] = s;
    n = total;
    if (n > 10) {
        n = 10;
    }
    max = 0;
    if (D_80106682 == 0) {
        flags = 0x500;
        center = 0;
    } else {
        flags = 0x30;
        center = 1;
    }
    if (D_80106682 & 0x80) {
        sel = n - (D_80106682 & 0xF);
    }
    for (i = 0; i < n; i++) {
        if (i != 0) {
            str[i] = func_80007FF8(str[i - 1]);
        }
        if (((D_80106682 & 0x80) != 0) & (i >= sel)) {
            break;
        }
#ifdef TARGET_PC
        /* PC: the line's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
        img[i] = func_800DF3BC_ovl1(menu_key_text(str[i]), flags | 1);
#else
        img[i] = func_800DF3BC_ovl1(str[i], flags | 1);
#endif
        if (img[i] == NULL) {
            return;
        }
        if (max < img[i]->unkC) {
            max = img[i]->unkC;
        }
    }
    GW(g++, 0xFB000000, 0);
    GW(g++, 0xFA000000, 0xFF);
    if (D_80106682 & 0x80) {
        func_8000A3B8(&g);
        GW(g++, 0xE3000C00, 0);
        func_800EFFD4_ovl1(&g, img, sel);
        func_800EFCC4_ovl1(&g, str[sel], 0xF0, 0x78, D_801066D8, 1);
    } else {
        if (D_801066D8 < 8) {
            t = D_801066D8;
        } else if (D_801066D8 < 0x800) {
            t = 8;
        } else {
            t = 0x808 - D_801066D8;
        }
        switch (D_80106682) {
        case 0:
            x = (0x1E0 - max) / 2;
            y = 0x18;
            func_800EF798_ovl1(&g, x, 0x18, max, total * 16, t);
            break;
        case 1:
            y = 0x18;
            break;
        case 4:
            func_800DE14C_ovl1(&g, -(t * 16));
            GW(g++, 0xFA000000, 0xFF);
        case 3:
            y = 0xD8 - n * 16;
            break;
        default:
            y = (0xF0 - n * 16) / 2;
            break;
        }
        if (D_801066D8 >= 8 && D_801066D8 < 0x800) {
            func_8000A3B8(&g);
            GW(g++, 0xE3000C00, 0);
            sel = func_800EFB5C_ovl1(&g, img, x, y, n, D_801066D8 - 8, center);
        } else {
            sel = 0x800;
        }
        if (D_801066D8 >= sel + 8 && D_801066D8 < 0x800) {
            D_801066D8 = 0x400;
        } else if (!(D_801066D8 >= 0x400 && D_801066D8 < 0x800)) {
            D_801066D8 += 2;
        }
    }
    *arg0 = g;
}
