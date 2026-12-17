#include "common.h"

extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern void func_8001AC44(s32, void *);
extern s32 D_80047E90;
extern u8 D_80097FE0[];
extern u8 D_80097FE2[];
extern u8 func_800F4BAC[];

/* func_8000AB9C - name: costumeLooksByte3C(id, costume)
 *
 * Unpacks the looks of wrestler id's costume (from +0x31 of its costume record, func_8000B530) into a 0x40-byte local
 * buffer (func_8001AC44) and returns its byte 0x3C, signed.
 *
 * Worth knowing:
 *   - Its C takes no parameters: id and costume reach func_8000B530 unchanged in a0 and a1.
 *   - What byte 0x3C of the looks means is not known. Overlays 3 and 5 call it.
 */
s8 func_8000AB9C(void) {
    u8 buf[0x40];
    func_8001AC44((s32)func_8000B530() + 0x31, buf);
    return *(s8 *)(buf + 0x3C);
}



