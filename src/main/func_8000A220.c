#include "common.h"

s32 func_80008214(u32);
extern u32 D_8009EDD8;

/* func_8000A220 - name: textSlotMarkFree(slot)
 *
 * Marks a text slot to be freed: its text becomes -1, and a text kept in the block D_8009EDD8 is given back
 * (func_80008214).
 */
void func_8000A220(u32 *arg0) {
    u32 ptr;

    ptr = *arg0;
    if (ptr != 0) {
        if ((ptr >= (u32) D_8009EDD8) && (ptr < (u32) (D_8009EDD8 + 0xDC0))) {
            func_80008214(ptr);
        }
        *arg0 = -1U;
    }
}
