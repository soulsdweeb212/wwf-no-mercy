#include "common.h"

typedef struct TextWin {
    u8 *unk0;
#ifdef TARGET_PC
    /* PC: the image's address; the record's layout is TextSlot's (port_decls.h). */
    u8 *unk4;
#else
    s32 unk4;
#endif
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} TextWin;
#ifdef TARGET_PC
/* PC: TextWin is this file's view of a TextSlot (port_decls.h); its fields lie where TextSlot's do. */
_Static_assert(offsetof(TextWin, unk4) == offsetof(TextSlot, image) && offsetof(TextWin, unkC) == offsetof(TextSlot, pitch) &&
                   offsetof(TextWin, unkE) == offsetof(TextSlot, height) &&
                   offsetof(TextWin, unk10) == offsetof(TextSlot, width),
               "TextWin's layout");
#endif
extern u8 D_80069660;
extern u8 D_80069661;
extern u8 D_80069662;
extern s32 D_80069664;
s32 func_80007F34(u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008630 and func_80008968 */
s32 func_80008630(u8);
s32 func_80008968(u8 *, s32, s32, s32, s32, s32);
#endif
u8 func_80008A58(u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008AEC and func_80008D6C */
s32 func_80008AEC(u8 *, s32, s32, s32, s32, s32);
s32 func_80008D6C(u8, s32, s32, s32, s32, s32);
#endif

/* func_800090CC - name: drawTextImage(slot, flags)
 *
 * Draws the text of a text slot (+0x00) into the slot's image (+0x04: 4 bits a pixel, rows pitch (+0x0C) pixels
 * apart), code by code as measureText (func_80008E9C) lists the codes: characters with func_80008AEC, names with
 * func_80008968, pictures with func_80008D6C, and "@c" changes the pen's colour (func_80008A58). The pen starts at
 * (border, border), border being D_80069664, and each new line is 14 pixels lower (24 with flag 0x8000). With flag 2
 * the text runs right to left: the pen starts at the width (+0x10) minus the border and moves to the left.
 *
 * Before it draws, it sets the text's colour D_80069660 and the pen's colour D_80069661 by flags & 0x700 (0: 0xF,
 * 0x100: 0xA, 0x200: 0xC, 0x300: 0xD, 0x400: 0xB, 0x600: 6, 0x700: 7, any other: 1), and the outline's colour
 * D_80069662 to 1.
 *
 * Terms:
 *   text slot   an entry of the text table D_80091C84 (see textChecksum, func_80008694).
 *   colour      the 4-bit number that a pixel of the image holds; the letters func_80008A58 takes for them suggest
 *               W 0xF white, R 0xA red, G 0xC green, B 0xD blue, Y 0xB yellow and K 1 black (inferred), and P 6,
 *               O 9 and C 7.
 *
 * Worth knowing:
 *   - Only func_80009F6C calls it, after measureText and after clearing the image.
 *   - After a new line the pen goes back to column 0 (with flag 2: to the full width), not to the border as on the
 *     first line.
 *   - "#n" only moves the pen, by n pixels. Pictures keep their own colours: func_80008D6C does not read the pen's.
 *   - func_80008A58 reads D_80069660 for "@h" and for a letter it does not know; func_80009DD0 hands D_80069662 to
 *     func_80009C94, which draws the outline (flags 0x20 and 0x30).
 */
void func_800090CC(TextWin *w, s32 flags) {
    u8 *p;
    s32 x;
    s32 y;
    s32 lineH;
    s32 adv;
    s32 done;
    u8 c;

    D_80069662 = 1;
    switch (flags & 0x700) {
    case 0:
        D_80069661 = 0xF;
        break;
    case 0x100:
        D_80069661 = 0xA;
        break;
    case 0x200:
        D_80069661 = 0xC;
        break;
    case 0x300:
        D_80069661 = 0xD;
        break;
    case 0x400:
        D_80069661 = 0xB;
        break;
    case 0x600:
        D_80069661 = 6;
        break;
    case 0x700:
        D_80069661 = 7;
        break;
    default:
        D_80069661 = 1;
        break;
    }
    p = w->unk0;
    D_80069660 = D_80069661;
    if (flags & 2) {
        x = w->unk10 - D_80069664;
    } else {
        x = D_80069664;
    }
    y = D_80069664;
    lineH = 0xE;
    if (flags & 0x8000) {
        lineH = 0x18;
    }
    done = 0;
    while (*p != 0 && !done) {
        c = *p;
        adv = 0;
        switch (c) {
        case '\n':
            if (flags & 1) {
                done = 1;
            } else {
                x = 0;
                if (flags & 2) {
                    x = w->unk10;
                }
                y += lineH;
                p++;
            }
            break;
        case '#':
            if (p[1] == c) {
                adv = func_80008AEC(p, w->unk4, x, y, w->unkC, flags);
            } else {
                adv = func_80008630(p[1]);
            }
            p += 2;
            break;
        case '%':
            if (p[1] == c) {
                adv = func_80008AEC(p, w->unk4, x, y, w->unkC, flags);
                p += 2;
            } else {
                adv = func_80008968(p + 1, w->unk4, x, y, w->unkC, flags);
                p += 4;
            }
            break;
        case '$':
            if (p[1] == c) {
                adv = func_80008AEC(p, w->unk4, x, y, w->unkC, flags);
            } else {
                adv = func_80008D6C(p[1], w->unk4, x, y, w->unkC, flags);
            }
            p += 2;
            break;
        case '@':
            if (p[1] == c) {
                adv = func_80008AEC(p, w->unk4, x, y, w->unkC, flags);
            } else {
                D_80069661 = func_80008A58(p[1]);
            }
            p += 2;
            break;
        default:
            adv = func_80008AEC(p, w->unk4, x, y, w->unkC, flags);
            p += func_80007F34(p);
            break;
        }
        if (flags & 2) {
            x -= adv;
        } else {
            x += adv;
        }
    }
}
