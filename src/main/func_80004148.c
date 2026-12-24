#include "common.h"

extern s32 func_8000401C(void *);
extern s32 func_80030560(void *, s32, s32, void *, s32, void *);
extern void osInvalDCache(void *, s32);
extern void func_80036CD0(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares the flash page buffer D_80062DA8 */
extern char D_80062DA8[], D_80062FA8[], D_80062FC8[], D_80062FE0[];
extern s32 D_80062DAC;
#else
extern char D_80062FA8[], D_80062FC8[], D_80062FE0[];
#endif

/* func_80004148 - name: flashReadPage(page)
 *
 * Reads flash page `page` into the page buffer D_80062DA8 (osFlashReadArray, waiting for its message on D_80062FC8)
 * and checks it: its checksum (func_8000401C) must equal the one stored at its +4. Tries up to eight times. Returns 0
 * when the page read right, else -1 (also for a page number of 0x3FE or more).
 *
 * Terms:
 *   page   0x80 bytes of the flash; the game uses pages 0 to 0x3FD (eight sectors of 0x80 pages, func_80003E90).
 */
#ifdef TARGET_PC
/* PC: the page read is port_decls.h's FlashPage D_80062DA8; the N64's D_80062DAC is its checksum. The chip keeps the
 * N64's bytes (func_80004054), so the checksum is checked over them as they come, and the page's numbers are then
 * turned into the PC's order (flash_page_from_n64, port_decls.h), also after a failed read, whose bytes the callers
 * still look at. */
s32 func_80004148(s32 arg0) {
    s32 ret = -1;
    s16 i;
    if ((u32)(arg0 & 0xFFFF) < 0x3FE) {
        for (i = 0; i < 8; i++) {
            osInvalDCache(&D_80062DA8, sizeof(FlashPage));
            while (func_80030560(D_80062FA8, 0, (s16)arg0, &D_80062DA8, 1, D_80062FC8) != 0) {
            }
            func_80036CD0(D_80062FC8, D_80062FE0, 1);
            if (func_8000401C(&D_80062DA8) == D_80062DA8.checksum) {
                ret = 0;
                break;
            }
        }
        flash_page_from_n64(&D_80062DA8);
    }
    return ret;
}
#else
s32 func_80004148(s32 arg0) {
    s32 ret = -1;
    s16 i;
    if ((u32)(arg0 & 0xFFFF) < 0x3FE) {
        for (i = 0; i < 8; i++) {
            osInvalDCache(D_80062DA8, 0x80);
            while (func_80030560(D_80062FA8, 0, (s16)arg0, D_80062DA8, 1, D_80062FC8) != 0) {
            }
            func_80036CD0(D_80062FC8, D_80062FE0, 1);
            if (func_8000401C(D_80062DA8) == D_80062DAC) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#endif
