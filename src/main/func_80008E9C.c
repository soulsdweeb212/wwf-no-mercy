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
