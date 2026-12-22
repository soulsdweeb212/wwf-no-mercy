#include "common.h"

typedef struct {
    u8 *f0;
#ifdef TARGET_PC
    /* PC: an address, 4 bytes on the N64 (port_decls.h, TextSlot). */
    char p4[sizeof(u8 *)];
#else
    char p4[4];
#endif
    s32 f8;
    s16 fC;
    s16 fE;
    u16 f10;
} T;
#ifdef TARGET_PC
/* PC: T is this file's view of a TextSlot (port_decls.h); its fields lie where TextSlot's do. */
_Static_assert(offsetof(T, f8) == offsetof(TextSlot, size) && offsetof(T, fC) == offsetof(TextSlot, pitch) &&
                   offsetof(T, fE) == offsetof(TextSlot, height) && offsetof(T, f10) == offsetof(TextSlot, width),
               "T's layout");
#endif
extern s32 D_80069664;
extern s32 func_80007F34(u8 *);
extern s32 func_80008594(u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008630 and func_800088D4 */
extern s32 func_80008630(u8);
extern s32 func_800088D4(u8 *, s32);
#endif

/* func_80008E9C - name: measureText(slot, flags)
 *
 * Measures the text of a text slot (+0x00) before it is drawn: walks it code by code, adding up each line's width in
 * pixels, and writes the size of the image that will hold it: the width (+0x10, the widest line + 1), the height
 * (+0x0E, the lines times the line height, + 1), the pitch (+0x0C) and the image's bytes (+0x08, pitch * height / 2:
 * 4 bits a pixel). Width and height both grow by twice the border D_80069664; flag 8 adds 8 columns more (16 with
 * flag 0x8000).
 *
 * The codes of a text, as this function and drawTextImage (func_800090CC) read them:
 *   0x0A        a new line; with flag 1 the text ends there (one line only).
 *   #n          a space n pixels wide (n one base-36 digit, func_80008630).
 *   %xyz        a name, by the three-digit code xyz (func_800088D4 measures it, func_80008968 draws it).
 *   $n          picture n, 20 pixels wide and 14 high (func_80008D6C draws it).
 *   @c          the colour changes to the one the letter c names (func_80008A58); it takes no room.
 *   ## %% $$ @@ the character itself ('#', '%', '$' or '@').
 *   other       a character of one or two bytes (func_80007F34), as wide as its glyph (func_80008594).
 *
 * Terms:
 *   text slot     an entry of the text table D_80091C84 (see textChecksum, func_80008694).
 *   pitch         the pixels from one row of the image to the next: the width + 2, rounded up to a multiple of 16.
 *   line height   14 pixels, or 24 with flag 0x8000 (the large font, func_800084E0).
 *   border        D_80069664: pixels of room on every side, which func_80009F6C sets from flags & 0x30 (0x10: 8,
 *                 0x20: 2, 0x30: 1, else 0) for the outline that func_80009DD0 then draws round the letters
 *                 (inferred).
 *
 * Worth knowing:
 *   - Callers: func_80009F6C, which then allocates the image and draws the text into it, and overlay 3's
 *     func_80113540_ovl3, which wants only the width (+0x10) and passes flags 0 and a slot on the stack. That caller
 *     does not set D_80069664, so its width includes twice the border that the last text drawn left there.
 *   - Flag 8 makes room for func_80009B30, which shifts each row of a line sideways by an amount that grows towards
 *     the line's top (inferred: slanted letters).
 */
void func_80008E9C(T *arg0, s32 arg1) {
    u8 *s;
    s32 done;
    s32 w;
    s32 maxw;
    s32 h;
    s32 lh;
    u8 c;
    s32 pad[2];

    s = arg0->f0;
    done = 0;
    w = 0;
    maxw = 0;
    if (arg1 & 0x8000) {
        lh = 0x18;
        h = 0x18;
    } else {
        lh = 0xE;
        h = 0xE;
    }
    while (*s != 0 && !done) {
        c = *s;
        switch (c) {
        case 0xA:
            if (arg1 & 1) {
                done = 1;
            } else {
                w = 0;
                h += lh;
                s++;
            }
            break;
        case 0x23:
            if (s[1] == c) {
                w += func_80008594(s, arg1);
            } else {
                w += func_80008630(s[1]);
            }
            s += 2;
            break;
        case 0x25:
            if (s[1] == c) {
                w += func_80008594(s, arg1);
                s += 2;
            } else {
                w += func_800088D4(s + 1, arg1);
                s += 4;
            }
            break;
        case 0x24:
            if (s[1] == c) {
                w += func_80008594(s, arg1);
            } else {
                w += 0x14;
            }
            s += 2;
            break;
        case 0x40:
            if (s[1] == c) {
                w += func_80008594(s, arg1);
            }
            s += 2;
            break;
        default:
            w += func_80008594(s, arg1);
            s += func_80007F34(s);
            break;
        }
        if (maxw < w) {
            maxw = w;
        }
    }
    arg0->fE = h + 1;
    arg0->f10 = maxw + 1;
    arg0->f10 += D_80069664 * 2;
    arg0->fE += D_80069664 * 2;
    if (arg1 & 8) {
        u16 t;
        if (arg1 & 0x8000) {
            t = arg0->f10 + 0x10;
        } else {
            t = arg0->f10 + 8;
        }
        arg0->f10 = t;
    }
    arg0->fC = (arg0->f10 + 0x11) & ~0xF;
    arg0->f8 = (arg0->fC * arg0->fE) >> 1;
}
