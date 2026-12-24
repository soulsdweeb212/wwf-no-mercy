#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

extern s16 D_8015832C;
extern s32 D_8015B9E0;
#ifdef TARGET_PC
/* PC: the menu record and its entry are addresses, which the N64 code keeps in s32 parameters (port_decls.h).
 * func_8010DAF8_ovl3's definition takes them as pointers. */
s32 func_8010DAF8_ovl3(void *menu, s32 code, void *entry);

s32 func_8010F0A8_ovl3(s32 next, void *menu, void *entry) {
    if (next < 0x2B) {
        return next;
    }
    switch (next & 0x7F00) {
    case 0x400:
        do {
            next = func_8010DAF8_ovl3(menu, next, entry);
        } while (next & 0x400);
        return next;
    case 0x200:
        if (D_8015832C > 0) {
            D_8015832C--;
            D_8015B9E0 = 0x403;
            next = 0x200;
        } else {
            next = -1;
        }
        break;
    case 0:
        next = -1;
        break;
    default:
        next = 0x2A;
        break;
    }
    return next;
}
#else
s32 func_8010DAF8_ovl3(s32, s32, s32);

/* func_8010F0A8_ovl3 - name: resolveNextScreen(next, screen, entry)
 *
 * Turns what an entry chose into the screen to go to: a screen (below 0x2B) as it is; a 0x4xx code runs
 * func_8010DAF8_ovl3 for screen and entry until it gives something else; 0x2xx goes back one screen (0x200, with
 * D_8015B9E0 = 0x403) when the back stack is not empty, else -1; a code with none of bits 8 to 14 gives -1, any other
 * 0x2A.
 *
 * Terms:
 *   back stack  D_80158218, up to 0x40 halfwords (a screen in the low byte, its chosen entry in the high byte),
 *               D_8015832C the number on it; func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops.
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - The C keeps screen and entry in s32 parameters; they are the addresses of the screen's and the entry's records.
 */
s32 func_8010F0A8_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 < 0x2B) {
        return arg0;
    }
    switch (arg0 & 0x7F00) {
    case 0x400:
        do {
            arg0 = func_8010DAF8_ovl3(arg1, arg0, arg2);
        } while (arg0 & 0x400);
        return arg0;
    case 0x200:
        if (D_8015832C > 0) {
            D_8015832C--;
            D_8015B9E0 = 0x403;
            arg0 = 0x200;
        } else {
            arg0 = -1;
        }
        break;
    case 0:
        arg0 = -1;
        break;
    default:
        arg0 = 0x2A;
        break;
    }
    return arg0;
}
#endif
