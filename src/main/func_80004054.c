#include "common.h"

extern s32 func_8000401C(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80004148 (it takes an s32) */
extern s32 func_80004148(s16);
#endif
extern s32 func_80030370(void *, s32, void *, void *);
#ifdef TARGET_PC
/* PC: libultra's osFlashWriteArray(pageNum), with the type of the game's definition (src/main/func_80030410.c: an
 * s32; libultra says u32, the same bits for every page passed); the port replaces it (pc_rules.md 3.15). */
s32 func_80030410(s32 pageNum);
#else
extern s32 func_80030410(s16);
#endif
extern void func_80034440(void *, s32);
extern s32 func_80036600(void *, void *, s32);
extern void func_80036CD0(void *, void *, s32);
#ifdef TARGET_PC
/* PC: the page read and the page to write are port_decls.h's FlashPage D_80062DA8 and D_80062EA8; D_80062EAC is the
 * second's checksum (docs/port.md, "Names inside other objects"). */
extern char D_80062FA8[], D_80062FC8[], D_80062FE0[];
#define D_80062EAC D_80062EA8.checksum
#else
extern char D_80062DA8[], D_80062EA8[], D_80062FA8[], D_80062FC8[], D_80062FE0[];
extern s32 D_80062EAC;
#endif

/* func_80004054 - name: flashWritePage(page)
 *
 * Writes the page buffer D_80062EA8 (0x80 bytes) to flash page `page` and checks it: stores its checksum
 * (func_8000401C) at +4, sends it to the chip's buffer (osFlashWriteBuffer, waiting for its message on D_80062FC8),
 * writes the chip's buffer into the page (osFlashWriteArray), reads the page back (func_80004148) and compares the two
 * (bcmp). Returns 0 when the page holds the buffer, else -1 (also for a page number of 0x3FE or more).
 */
s32 func_80004054(s16 arg0) {
    s32 ret = -1;
    if ((u32)(arg0 & 0xFFFF) < 0x3FE) {
#ifdef TARGET_PC
        /* PC: the chip keeps the N64's bytes, so the page goes to it as n64Page, with its numbers turned
         * (flash_page_to_n64, port_decls.h), and the checksum is worked out over those bytes. D_80062EAC keeps the
         * checksum word as the chip has it, which is how func_80004148 hands the page back for the comparison below. */
        FlashPage n64Page;
        flash_page_to_n64(&n64Page, &D_80062EA8);
        n64Page.checksum = func_8000401C(&n64Page);
        D_80062EAC = n64Page.checksum;
        func_80034440(&n64Page, sizeof(FlashPage));
        while (func_80030370(D_80062FA8, 0, &n64Page, D_80062FC8) != 0) {
        }
#else
        D_80062EAC = func_8000401C(D_80062EA8);
        func_80034440(D_80062EA8, 0x80);
        while (func_80030370(D_80062FA8, 0, D_80062EA8, D_80062FC8) != 0) {
        }
#endif
        func_80036CD0(D_80062FC8, D_80062FE0, 1);
        if (func_80030410(arg0) != 0) return ret;
        if (func_80004148(arg0) != 0) return ret;
#ifdef TARGET_PC
        /* PC: the page written against the page read back, by their addresses (see above). */
        ret &= -(func_80036600(&D_80062EA8, &D_80062DA8, sizeof(FlashPage)) != 0);
#else
        ret &= -(func_80036600(D_80062EA8, D_80062DA8, 0x80) != 0);
#endif
    }
    return ret;
}
